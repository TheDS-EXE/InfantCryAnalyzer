#pragma once
#include <Arduino.h>

// Start the I2S microphone at the given sample rate.
bool audioBegin(uint32_t sampleRate);

// Record 'count' samples (16-bit) into 'out'. Blocks until done.
// 'onChunk' (optional) is called many times while recording so the
// servo/LED keep updating. Returns false if the mic gave no data.
bool audioRecord(int16_t* out, size_t count, void (*onChunk)() = nullptr);
