#pragma once
#include <stdint.h>
struct Verse { const char *ref; const char *text; };
static const Verse verses[] = {
  {"PSALM 23:1", "The LORD is my shepherd; I shall not want."},
  {"PSALM 46:1", "God is our refuge and strength, a very present help in trouble."},
  {"PHILIPPIANS 4:13", "I can do all things through Christ which strengtheneth me."},
  {"1 THESS. 5:16", "Rejoice evermore."},
  {"1 THESS. 5:17", "Pray without ceasing."},
  {"PSALM 119:105", "Thy word is a lamp unto my feet, and a light unto my path."},
  {"PROVERBS 3:5", "Trust in the LORD with all thine heart; and lean not unto thine own understanding."},
  {"PSALM 56:3", "What time I am afraid, I will trust in thee."},
  {"ROMANS 12:12", "Rejoicing in hope; patient in tribulation; continuing instant in prayer;"},
  {"1 JOHN 4:19", "We love him, because he first loved us."},
  {"PSALM 118:24", "This is the day which the LORD hath made; we will rejoice and be glad in it."},
  {"MATTHEW 5:8", "Blessed are the pure in heart: for they shall see God."}
};
constexpr uint8_t verseCount=sizeof(verses)/sizeof(verses[0]);
