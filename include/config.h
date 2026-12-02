#pragma once
// strava-epd — shared config (no secrets in this file).
// Secrets live in include/secrets.h (git-ignored). See secrets.h.example.

// ---------- Display ----------
// 7.5" 800x480 B/W. GDEY075T7 driver covers both the Good Display
// GDEY075T7 and the Waveshare 7.5" V2 (same UC8179 panel).
// If your panel is the older GDEW075T7 (EK79655), change the driver in
// src/main.cpp to GxEPD2_750_T7 and rebuild.
#define DISPLAY_WIDTH 800
#define DISPLAY_HEIGHT 480

// DESPI-C02 -> FireBeetle 2 ESP32-E (verified wiring, lmarzen/esp32-weather-epd)
//   DESPI-C02 BUSY -> GPIO 14
//   DESPI-C02 RES  -> GPIO 21
//   DESPI-C02 D/C  -> GPIO 22
//   DESPI-C02 CS   -> GPIO 13
//   DESPI-C02 SCK  -> GPIO 18
//   DESPI-C02 SDI  -> GPIO 23 (MOSI)
//   DESPI-C02 GND  -> GND
//   DESPI-C02 3.3V -> 3V3
//   DESPI-C02 RESE switch -> 0.47
#define EPD_CS_PIN 13
#define EPD_DC_PIN 22
#define EPD_RST_PIN 21
#define EPD_BUSY_PIN 14
#define EPD_SCK_PIN 18
#define EPD_MOSI_PIN 23

// ---------- Time ----------
// America/Chicago. Week starts Sunday. Refresh is once a day at 6:00 AM
// local time (see sleepUntilNext6am() in main.cpp).
#define TIMEZONE_STR "CST6CDT,M3.2.0,M11.1.0"  // POSIX TZ for Chicago
#define NTP_SERVER_1 "pool.ntp.org"
#define NTP_SERVER_2 "time.nist.gov"
#define REFRESH_HOUR_LOCAL 6  // 6 AM

// ---------- Units ----------
// Miles, feet, watts. Change only if you also change the labels in main.cpp.
#define METERS_PER_MILE 1609.344
#define METERS_PER_FOOT 0.3048

// ---------- Strava ----------
// The device fetches only this week's activities (Sunday 00:00 local
// through now). Strava rate limits are 100 req / 15 min, 1000 / day —
// this build uses ~1 + N_activities + N_rides calls per wake, well under.
#define STRAVA_ACTIVITIES_PER_PAGE 50
#define STRAVA_API_BASE "https://www.strava.com/api/v3"
#define STRAVA_TOKEN_URL "https://www.strava.com/oauth/token"

// ---------- Power ----------
// Wake, fetch, draw, hibernate, then deep sleep until next 6 AM.
// On a fetch/WiFi error, sleep 1 hour and retry so one bad morning
// does not blank the display for a full day.
#define SLEEP_ON_ERROR_SEC (60 * 60)
#define WIFI_TIMEOUT_MS 20000
#define HTTP_TIMEOUT_MS 15000
