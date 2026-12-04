#include "battery.h"
#include <Arduino.h>

// reTerminal E1004: the battery reaches GPIO1 through a 1:2 divider that
// GPIO21 switches on, so it draws nothing while the frame sleeps.
static constexpr int PIN_BAT_ADC = 1, PIN_BAT_EN = 21;

static constexpr int LOW_MV = 3450;     // about 5% left
static constexpr int CLEAR_MV = 3700;   // charged again: well above 5%

RTC_DATA_ATTR static bool g_low = false;
static int g_mv = 0;

void battery_read() {
  pinMode(PIN_BAT_EN, OUTPUT);
  digitalWrite(PIN_BAT_EN, HIGH);
  analogReadResolution(12);
  analogSetPinAttenuation(PIN_BAT_ADC, ADC_11db);
  delay(10);
  long sum = 0;
  for (int i = 0; i < 16; ++i) sum += analogReadMilliVolts(PIN_BAT_ADC);
  digitalWrite(PIN_BAT_EN, LOW);
  g_mv = (int)(sum / 16) * 2;

  if (g_mv < 2500) return;   // no battery, or a bad reading: leave the label as it was
  if (g_mv <= LOW_MV) g_low = true;
  else if (g_mv >= CLEAR_MV) g_low = false;
}

int battery_mv() { return g_mv; }

// A typical lithium cell resting under a light load.
int battery_percent() {
  static const int mv[]  = {3300, 3450, 3550, 3630, 3680, 3720, 3770, 3820, 3900, 3980, 4100, 4200};
  static const int pct[] = {   0,    5,   10,   20,   30,   40,   50,   60,   70,   80,   90,  100};
  const int n = sizeof(mv) / sizeof(mv[0]);
  if (g_mv <= mv[0]) return 0;
  if (g_mv >= mv[n - 1]) return 100;
  int i = 1;
  while (g_mv > mv[i]) ++i;
  return pct[i - 1] + (pct[i] - pct[i - 1]) * (g_mv - mv[i - 1]) / (mv[i] - mv[i - 1]);
}

bool battery_low() { return g_low; }
