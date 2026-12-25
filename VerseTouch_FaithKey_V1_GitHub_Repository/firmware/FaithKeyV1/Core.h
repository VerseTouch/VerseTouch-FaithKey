#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

namespace fk {
struct DateTime { int y, mo, d, h, m, s; };
inline bool leap(int y) { return y%4==0 && (y%100!=0 || y%400==0); }
inline int daysInMonth(int y,int m) {
  const int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
  return m<1||m>12 ? 0 : days[m-1]+(m==2&&leap(y));
}
inline bool valid(DateTime t) {
  return t.y>=2000 && t.y<=2099 && t.mo>=1 && t.mo<=12 &&
         t.d>=1 && t.d<=daysInMonth(t.y,t.mo) && t.h>=0 && t.h<24 &&
         t.m>=0 && t.m<60 && t.s>=0 && t.s<60;
}
inline uint32_t dayNumber(DateTime t) {
  uint32_t n=0;
  for(int y=2000;y<t.y;y++) n+=365+leap(y);
  for(int m=1;m<t.mo;m++) n+=daysInMonth(t.y,m);
  return n+t.d-1;
}
inline uint8_t weekday(DateTime t) { return (dayNumber(t)+6)%7; }
inline int bcd(uint8_t x) {
  return (x>>4)>9 || (x&15)>9 ? -1 : 10*(x>>4)+(x&15);
}
inline uint8_t toBCD(int x) { return uint8_t(((x/10)<<4)|(x%10)); }
inline bool decodeRTC(const uint8_t b[7],DateTime &t) {
  int yr=bcd(b[6]);
  if(yr<0) return false;
  t={2000+yr,bcd(b[5]&0x1f),bcd(b[4]&0x3f),bcd(b[2]&0x3f),
     bcd(b[1]&0x7f),bcd(b[0]&0x7f)};
  return valid(t);
}
inline bool parseTime(const char *p,DateTime &t) {
  if(strlen(p)!=19 || p[4]!='-' || p[7]!='-' || p[10]!=' ' ||
     p[13]!=':' || p[16]!=':') return false;
  for(int i=0;i<19;i++) if(i!=4&&i!=7&&i!=10&&i!=13&&i!=16 &&
      (p[i]<'0'||p[i]>'9')) return false;
  return sscanf(p,"%4d-%2d-%2d %2d:%2d:%2d",
                &t.y,&t.mo,&t.d,&t.h,&t.m,&t.s)==6 && valid(t);
}
enum Event { None, Tap, Hold };
class Button {
  bool raw=false, stable=false, held=false;
  uint32_t changed=0, down=0;
public:
  Event update(bool pressed,uint32_t now) {
    if(pressed!=raw) { raw=pressed; changed=now; }
    if(raw!=stable && uint32_t(now-changed)>=30) {
      stable=raw;
      if(stable) { down=now; held=false; }
      else if(!held) return Tap;
    }
    if(stable && raw && !held && uint32_t(now-down)>=800) {
      held=true; return Hold;
    }
    return None;
  }
};
inline uint8_t daily(DateTime t,uint8_t count) { return count ? dayNumber(t)%count : 0; }
inline uint8_t next(uint8_t cur,uint8_t count,uint32_t &seed) {
  if(count<2) return 0;
  if(!seed) seed=0x9e3779b9;
  seed^=seed<<13; seed^=seed>>17; seed^=seed<<5;
  return (cur+1+seed%(count-1))%count;
}
inline bool validFavorite(uint8_t a,uint8_t b,uint8_t count) {
  return a<count && uint8_t(a^b)==0xff;
}
}
