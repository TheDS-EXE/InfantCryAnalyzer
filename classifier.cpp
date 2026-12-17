#include "classifier.h"
#include "config.h"

#if USE_EDGE_IMPULSE
// ---------------- REAL MODEL (Edge Impulse) ----------------
#define EIDSP_QUANTIZE_FILTERBANK 0
#include EI_INFERENCING_HEADER

static int16_t windowBuf[EI_CLASSIFIER_RAW_SAMPLE_COUNT];

static int getData(size_t offset, size_t length, float* out) {
  numpy::int16_to_float(&windowBuf[offset], out, length);
  return 0;
}

uint32_t classifierSampleRate() { return EI_CLASSIFIER_FREQUENCY; }
size_t   classifierWindowSize() { return EI_CLASSIFIER_RAW_SAMPLE_COUNT; }
int16_t* classifierBuffer()     { return windowBuf; }

bool classifierRun(Prediction& out) {
  signal_t signal;
  signal.total_length = EI_CLASSIFIER_RAW_SAMPLE_COUNT;
  signal.get_data     = &getData;

  ei_impulse_result_t result = {};
  EI_IMPULSE_ERROR err = run_classifier(&signal, &result, false);
  if (err != EI_IMPULSE_OK) {
    Serial.printf("[model] run_classifier error %d\n", (int)err);
    return false;
  }

  out.cryScore = 0.0f;
  out.topLabel = "";
  out.topScore = 0.0f;
  for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
    const char* label = result.classification[i].label;
    float v = result.classification[i].value;
    if (v > out.topScore) { out.topScore = v; out.topLabel = label; }
    if (strcmp(label, CRY_LABEL) == 0) out.cryScore = v;
  }
  return true;
}

void classifierPrintInfo() {
  Serial.printf("[model] sample rate %d Hz, window %d samples, labels:",
                (int)EI_CLASSIFIER_FREQUENCY, (int)EI_CLASSIFIER_RAW_SAMPLE_COUNT);
  bool found = false;
  for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
    Serial.printf(" '%s'", ei_classifier_inferencing_categories[i]);
    if (strcmp(ei_classifier_inferencing_categories[i], CRY_LABEL) == 0) found = true;
  }
  Serial.println();
  if (!found) Serial.printf("[model] WARNING: no label named '%s' - fix CRY_LABEL in config.h\n", CRY_LABEL);
}

#else
// ---------------- STUB (model disabled) ----------------
static int16_t windowBuf[16000];

uint32_t classifierSampleRate() { return 16000; }
size_t   classifierWindowSize() { return 16000; }
int16_t* classifierBuffer()     { return windowBuf; }

bool classifierRun(Prediction& out) {
  out.cryScore = 0.0f;
  out.topLabel = "model_off";
  out.topScore = 0.0f;
  return true;
}

void classifierPrintInfo() {
  Serial.println("[model] DISABLED (USE_EDGE_IMPULSE = 0). Send 'c' in Serial Monitor to simulate a cry.");
}
#endif
