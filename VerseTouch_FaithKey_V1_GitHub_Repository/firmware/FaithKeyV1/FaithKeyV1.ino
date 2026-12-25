#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SharpMem.h>
#include <Adafruit_LittleFS.h>
#include <InternalFileSystem.h>
#include "Config.h"
#include "Core.h"
#include "Rtc.h"
#include "Verses.h"

using namespace Adafruit_LittleFS_Namespace;
Adafruit_SharpMem lcd(&SPI,PIN_LCD_CS,128,128,1000000);
fk::Button verseButton,saveButton;
fk::DateTime nowClock{};
bool clockOK=false, lcdOK=false, fsOK=false, clockPage=false, dirty=true;
uint32_t lastDay=UINT32_MAX, randomSeed=1, lastRTC=0, lastLCD=0, noticeAt=0;
uint8_t currentVerse=0, favorite=255;
const char *notice=nullptr;
const char *favPath="/faithkey.fav";
char command[48]; size_t commandLen=0; bool overflow=false;

bool readFavorite(uint8_t &out) {
  if(!fsOK) return false;
  File f(InternalFS);
  if(!f.open(favPath,FILE_O_READ)) return false;
  int a=f.read(),b=f.read(),extra=f.read();
  f.close();
  if(a<0||b<0||extra!=-1||!fk::validFavorite(a,b,verseCount)) return false;
  out=uint8_t(a); return true;
}
bool saveFavorite() {
  if(!fsOK) return false;
  if(favorite==currentVerse) return true;
  if(InternalFS.exists(favPath) && !InternalFS.remove(favPath)) return false;
  favorite=255;
  File f(InternalFS);
  if(!f.open(favPath,FILE_O_WRITE)) return false;
  uint8_t b[]={currentVerse,uint8_t(currentVerse^0xff)};
  bool ok=f.write(b,sizeof b)==sizeof b;
  f.close();
  uint8_t check;
  if(!ok||!readFavorite(check)||check!=currentVerse) { favorite=255; return false; }
  favorite=check; return true;
}
void showNotice(const char *s) { notice=s; noticeAt=millis(); dirty=true; }
void refreshClock() {
  bool old=clockOK;
  clockOK=readClock(nowClock);
  if(clockOK) {
    uint32_t day=fk::dayNumber(nowClock);
    if(day!=lastDay) { currentVerse=fk::daily(nowClock,verseCount); lastDay=day; }
  }
  if(old!=clockOK || clockOK) dirty=true;
}
void draw() {
  lcd.clearDisplayBuffer();
  lcd.setTextColor(0); // black
  lcd.setTextSize(1);
  lcd.setTextWrap(true);
  lcd.setCursor(2,2); lcd.print("VERSETOUCH");
  lcd.setCursor(104,2); lcd.print("FK1");
  lcd.drawFastHLine(0,12,128,0);
  char line[24];
  lcd.setCursor(2,17);
  if(clockOK) {
    snprintf(line,sizeof line,"%02d/%02d/%04d  %02d:%02d",nowClock.d,nowClock.mo,nowClock.y,nowClock.h,nowClock.m);
    lcd.print(line);
  } else lcd.print("SET DATE/TIME");
  lcd.drawFastHLine(0,28,128,0);
  if(clockPage) {
    lcd.setCursor(4,43); lcd.setTextSize(3);
    if(clockOK) { snprintf(line,sizeof line,"%02d:%02d",nowClock.h,nowClock.m); lcd.print(line); }
    else lcd.print("--:--");
    lcd.setTextSize(1); lcd.setCursor(4,79); lcd.print("USB serial setup");
    lcd.setCursor(4,89); lcd.print("BAT: -- (bench)");
  } else {
    lcd.setCursor(2,34); lcd.print(verses[currentVerse].text);
    lcd.setCursor(2,92); lcd.print(verses[currentVerse].ref);
  }
  lcd.drawFastHLine(0,106,128,0);
  lcd.setCursor(2,112);
  lcd.print(notice ? notice : "> NEXT   + RECALL");
  lcd.refresh(); // also alternates panel VCOM
}
void handleCommand() {
  fk::DateTime t{};
  if(strncmp(command,"TIME ",5)==0 && fk::parseTime(command+5,t)) {
    if(setClock(t)) { lastDay=UINT32_MAX; refreshClock(); Serial.println("OK time set"); }
    else Serial.println("ERR RTC write/read failed");
  } else if(strcmp(command,"GET")==0) {
    if(clockOK) {
      char b[24]; snprintf(b,sizeof b,"%04d-%02d-%02d %02d:%02d:%02d",nowClock.y,nowClock.mo,nowClock.d,nowClock.h,nowClock.m,nowClock.s);
      Serial.println(b);
    } else Serial.println("ERR clock invalid");
  } else Serial.println("TIME YYYY-MM-DD HH:MM:SS  |  GET");
}
void serialPoll() {
  // Bound work per cycle to avoid starving LCD refresh.
  for(uint8_t i=0;i<32 && Serial.available();i++) {
    char c=char(Serial.read());
    if(c=='\r'||c=='\n') {
      if(overflow) Serial.println("ERR line too long");
      else if(commandLen) { command[commandLen]=0; handleCommand(); }
      commandLen=0; overflow=false;
    } else if(!overflow) {
      if(commandLen<sizeof(command)-1) command[commandLen++]=c;
      else overflow=true;
    }
  }
}
void setup() {
  pinMode(PIN_VERSE,INPUT_PULLUP); pinMode(PIN_SAVE,INPUT_PULLUP);
  Serial.begin(115200); // do not wait for USB connection
  Wire.begin(); Wire.setClock(100000);
  lcdOK=lcd.begin();
  if(!lcdOK) Serial.println("ERR LCD init");
  fsOK=InternalFS.begin();
  readFavorite(favorite);
  refreshClock();
  randomSeed=micros() ^ (clockOK ? fk::dayNumber(nowClock)*86400UL+nowClock.h*3600UL+nowClock.m*60UL+nowClock.s : 0UL);
  Serial.println("FaithKey V1 bench: TIME YYYY-MM-DD HH:MM:SS");
}
void loop() {
  uint32_t now=millis();
  serialPoll();
  if(uint32_t(now-lastRTC)>=RTC_POLL_MS) { lastRTC=now; refreshClock(); }
  fk::Event e=verseButton.update(!digitalRead(PIN_VERSE),now);
  if(e==fk::Tap) { currentVerse=fk::next(currentVerse,verseCount,randomSeed); clockPage=false; dirty=true; }
  if(e==fk::Hold) { clockPage=!clockPage; dirty=true; }
  e=saveButton.update(!digitalRead(PIN_SAVE),now);
  if(e==fk::Tap) {
    if(favorite<verseCount) { currentVerse=favorite; clockPage=false; showNotice("FAVORITE"); }
    else showNotice("NO FAVORITE YET");
  }
  if(e==fk::Hold) { clockPage=false; showNotice(saveFavorite()?"VERSE SAVED":"SAVE FAILED"); }
  if(notice && uint32_t(now-noticeAt)>=NOTICE_MS) { notice=nullptr; dirty=true; }
  if(lcdOK && (dirty||uint32_t(now-lastLCD)>=LCD_REFRESH_MS)) {
    draw(); lastLCD=now; dirty=false;
  }
  delay(5); // bench scheduler, NOT production low-power sleep
}
