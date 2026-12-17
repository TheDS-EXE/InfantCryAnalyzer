#pragma once
#include <Arduino.h>

void actuatorsBegin();
void actuatorsTriggerCry();    // open mouth + flash LED (extends the timer if already active)
void actuatorsUpdate();        // call as often as possible (handles flashing + closing)
bool actuatorsActive();        // true while mouth is open / LED flashing

// Direct control (used by the test modes)
void actuatorsServoTo(int angle);
void actuatorsLedSet(bool on);
