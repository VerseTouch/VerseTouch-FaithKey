#include "../firmware/FaithKeyV1/Core.h"
#include "../firmware/FaithKeyV1/Verses.h"
#include <cassert>
#include <iostream>
int main() {
  using namespace fk;
  DateTime t{};
  assert(parseTime("2026-12-24 18:45:00",t)); assert(weekday(t)==4);
  assert(!parseTime("2026-02-29 12:00:00",t));
  assert(parseTime("2028-02-29 00:00:00",t));
  assert(!parseTime("2028-02-29 24:00:00",t));
  assert(!parseTime("2028-02-29 00:00:00x",t));
  assert(!parseTime("2028-02-29 00:00:0a",t));
  DateTime a={2026,12,31,23,59,59},b={2027,1,1,0,0,0};
  assert(dayNumber(b)==dayNumber(a)+1);
  assert(daily(a,verseCount)!=daily(b,verseCount));
  uint8_t raw[]={0x00,0x45,0x18,4,0x24,0x12,0x26};
  assert(decodeRTC(raw,t)&&t.y==2026&&t.mo==12&&t.h==18);
  raw[6]=0xFA; assert(!decodeRTC(raw,t));
  assert(validFavorite(2,0xfd,verseCount)); assert(!validFavorite(2,0xfc,verseCount));
  assert(!validFavorite(255,0,verseCount));
  uint32_t seed=42;
  uint8_t prev=0;
  for(int i=0;i<10000;i++) { auto n=next(prev,verseCount,seed); assert(n<verseCount&&n!=prev); prev=n; }
  Button btn;
  assert(btn.update(true,100)==None);
  assert(btn.update(false,110)==None);
  assert(btn.update(true,120)==None);
  assert(btn.update(true,150)==None);
  assert(btn.update(false,250)==None);
  assert(btn.update(false,280)==Tap);
  assert(btn.update(true,1000)==None);
  assert(btn.update(true,1030)==None);
  assert(btn.update(true,1830)==Hold);
  assert(btn.update(true,1900)==None);
  assert(btn.update(false,2000)==None);
  assert(btn.update(false,2030)==None);
  Button rollover;
  assert(rollover.update(true,0xfffffff0u)==None);
  assert(rollover.update(true,14u)==None);
  assert(rollover.update(true,814u)==Hold);
  std::cout<<"PASS: date validation, leap year, daily rollover, RTC BCD, favorite integrity, random no-repeat, debounce, hold, millis wrap\n";
}
