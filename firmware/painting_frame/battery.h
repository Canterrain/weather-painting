// The frame's battery: voltage, rough charge, and whether to ask for a charge.
#pragma once

// Reads the battery once; call it early in a wake, before Wi-Fi loads it down.
void battery_read();

int battery_mv();        // last reading, in millivolts
int battery_percent();   // rough charge from that voltage, 0-100

// Whether the painting should carry the "Battery low" label. It turns on at
// about 5% and stays on until the battery is charged well above that, so a
// battery sitting right at the edge doesn't flicker it on and off.
bool battery_low();
