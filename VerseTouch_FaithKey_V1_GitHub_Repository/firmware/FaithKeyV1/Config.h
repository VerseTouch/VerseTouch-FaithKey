#pragma once
// Arduino pin labels on Adafruit Feather nRF52832, NOT production module pads.
constexpr uint8_t PIN_LCD_CS=10;
constexpr uint8_t PIN_VERSE=5;
constexpr uint8_t PIN_SAVE=6;
constexpr uint8_t RTC_ADDR=0x52;
constexpr uint32_t LCD_REFRESH_MS=500; // maintain VCOM inversion continuously
constexpr uint32_t RTC_POLL_MS=1000;
constexpr uint32_t NOTICE_MS=2500;
