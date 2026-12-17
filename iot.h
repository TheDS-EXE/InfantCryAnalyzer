#pragma once
#include <Arduino.h>

void iotBegin();                              // starts Wi-Fi + upload task (if ENABLE_IOT = 1)
void iotUpdateStatus(bool cryNow, float score); // latest state (0.0 - 1.0 score)
void iotCountEvent();                         // call once per new cry event
