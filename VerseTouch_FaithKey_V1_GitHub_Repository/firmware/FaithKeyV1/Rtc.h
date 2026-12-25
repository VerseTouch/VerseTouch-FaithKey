#pragma once
#include <Wire.h>
#include "Core.h"
#include "Config.h"

// RV-3028-C7 calendar registers; no EEPROM/trickle-charge configuration writes.
inline bool rtcRead(uint8_t reg,uint8_t *p,uint8_t n) {
  Wire.beginTransmission(RTC_ADDR);
  Wire.write(reg);
  if(Wire.endTransmission(false)!=0) return false;
  if(Wire.requestFrom((uint8_t)RTC_ADDR,n)!=n) {
    while(Wire.available()) Wire.read();
    return false;
  }
  for(uint8_t i=0;i<n;i++) p[i]=uint8_t(Wire.read());
  return true;
}
inline bool rtcWrite(uint8_t reg,const uint8_t *p,uint8_t n) {
  Wire.beginTransmission(RTC_ADDR); Wire.write(reg);
  Wire.write(p,n); return Wire.endTransmission()==0;
}
inline bool readClock(fk::DateTime &t) {
  uint8_t status,ctrl,b[7],sec;
  if(!rtcRead(0x0e,&status,1)||(status&1) ||
     !rtcRead(0x10,&ctrl,1)||(ctrl&2)) return false;
  // Retry if seconds rollover occurs during sample.
  for(int attempt=0;attempt<3;attempt++) {
    if(!rtcRead(0,b,7)||!rtcRead(0,&sec,1)) return false;
    if((sec&0x7f)==(b[0]&0x7f)) {
      if(!rtcRead(0x0e,&status,1)||(status&1)) return false;
      return fk::decodeRTC(b,t);
    }
  }
  return false;
}
inline bool setClock(fk::DateTime t) {
  if(!fk::valid(t)) return false;
  uint8_t ctrl;
  if(!rtcRead(0x10,&ctrl,1)) return false;
  ctrl&=uint8_t(~3); // 24h mode; do not trigger RESET
  if(!rtcWrite(0x10,&ctrl,1)) return false;
  uint8_t b[]={fk::toBCD(t.s),fk::toBCD(t.m),fk::toBCD(t.h),
    fk::weekday(t),fk::toBCD(t.d),fk::toBCD(t.mo),fk::toBCD(t.y-2000)};
  if(!rtcWrite(0,b,7)) return false;
  // Write 1 to other write-zero-to-clear flags to preserve them; PORF=0.
  const uint8_t status=0x7e;
  if(!rtcWrite(0x0e,&status,1)) return false;
  fk::DateTime verified{};
  return readClock(verified);
}
