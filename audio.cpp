// Microphone driver using the Arduino "ESP_I2S" library.
// Works on ESP32 Arduino core 3.x and 4.x (the old driver/i2s.h was removed in 4.x).
#include "audio.h"
#include "config.h"
#include <ESP_I2S.h>

static I2SClass i2s;
static const size_t CHUNK = 256;
static int32_t rawBuf[CHUNK];

bool audioBegin(uint32_t sampleRate) {
  // setPins(bclk, ws, dout, din, mclk)
  i2s.setPins(PIN_MIC_SCK, PIN_MIC_WS, -1, PIN_MIC_SD, -1);
  i2s.setTimeout(1000);

  // INMP441 sends 24-bit data inside a 32-bit slot, mono.
  bool ok = i2s.begin(I2S_MODE_STD,
                      sampleRate,
                      I2S_DATA_BIT_WIDTH_32BIT,
                      I2S_SLOT_MODE_MONO,
                      MIC_USE_RIGHT_CHANNEL ? I2S_STD_SLOT_RIGHT : I2S_STD_SLOT_LEFT);
  return ok;
}

bool audioRecord(int16_t* out, size_t count, void (*onChunk)()) {
  size_t got = 0;
  while (got < count) {
    size_t want = min(CHUNK, count - got);
    size_t bytesRead = i2s.readBytes((char*)rawBuf, want * sizeof(int32_t));
    size_t n = bytesRead / sizeof(int32_t);
    if (n == 0) return false;               // mic not responding (check wiring)

    for (size_t i = 0; i < n; i++) {
      int32_t s = rawBuf[i] >> MIC_SHIFT;
      if (s > 32767)  s = 32767;
      if (s < -32768) s = -32768;
      out[got + i] = (int16_t)s;
    }
    got += n;
    if (onChunk) onChunk();
  }
  return true;
}