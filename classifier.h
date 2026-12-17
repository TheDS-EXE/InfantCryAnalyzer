#pragma once
#include <Arduino.h>

struct Prediction {
  float       cryScore;   // confidence of the cry class (0.0 - 1.0)
  const char* topLabel;   // label with the highest confidence
  float       topScore;
};

uint32_t classifierSampleRate();     // sample rate the model expects
size_t   classifierWindowSize();     // samples needed per inference
int16_t* classifierBuffer();         // fill this with audio, then call classifierRun
bool     classifierRun(Prediction& out);
void     classifierPrintInfo();      // prints labels (check CRY_LABEL matches)
