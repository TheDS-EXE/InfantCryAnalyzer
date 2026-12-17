// bismillah 10000 marks bonus pls
#include "config.h"
#include "audio.h"
#include "classifier.h"
#include "actuators.h"
#include "iot.h"

static int      cryStreak = 0;
static uint32_t cryEvents = 0;

// ekteb c to simulate a cry
static void handleSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'c' || c == 'C') {
      Serial.println("[test] simulated cry");
      if (!actuatorsActive()) { cryEvents++; iotCountEvent(); }
      actuatorsTriggerCry();
    }
  }
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(800);
  Serial.println("\n=== Infant Cry Analyzer ===");

  actuatorsBegin();

#if RUN_MODE == MODE_SERVO_TEST
  Serial.println("[mode] SERVO TEST");
#elif RUN_MODE == MODE_LED_TEST
  Serial.println("[mode] LED TEST");
#elif RUN_MODE == MODE_BOTH_TEST
  Serial.println("[mode] BOTH TEST (servo + LED)");
#elif RUN_MODE == MODE_IOT_DEMO
  Serial.println("[mode] IOT DEMO (fake cry for 25 s every 60 s)");
  iotBegin();
#else
  classifierPrintInfo();
  if (!audioBegin(classifierSampleRate())) {
    Serial.println("[audio] I2S init FAILED (check pins in config.h)");
  } else {
    Serial.println("[audio] microphone ready");
  }
  #if RUN_MODE == MODE_MIC_TEST
    Serial.println("[mode] MIC TEST - make noise, watch the numbers");
  #elif RUN_MODE == MODE_BROKEN
    iotBegin();
    Serial.println("[mode] BROKEN - any sound activates");
  #else
    iotBegin();
    Serial.println("[mode] NORMAL - listening...");
  #endif
#endif
}

//test modes 
static void servoTestLoop() {
  Serial.println("[test] OPEN");
  actuatorsServoTo(SERVO_OPEN_ANGLE);
  delay(1500);
  Serial.println("[test] CLOSED");
  actuatorsServoTo(SERVO_CLOSED_ANGLE);
  delay(1500);
}

static void ledTestLoop() {
  actuatorsLedSet(true);  Serial.println("[test] LED ON");  delay(500);
  actuatorsLedSet(false); Serial.println("[test] LED OFF"); delay(500);
}

// kol haga maa baad
static void bothTestLoop() {
  static bool first = true;
  static uint32_t last = 0;
  if (first || millis() - last > CRY_HOLD_MS + 2000) {
    first = false;
    last = millis();
    Serial.println("[test] BOTH: mouth open + LED flashing");
    actuatorsTriggerCry();
  }
  delay(10);  
}

static void iotDemoLoop() {
  static uint32_t lastTick = 0, cryStart = 0;
  static bool crying = false;
  uint32_t now = millis();
  if (now - lastTick < 1000) { delay(10); return; }
  lastTick = now;

  if (!crying && now - cryStart >= 60000) {
    crying = true;
    cryStart = now;
    cryEvents++;
    iotCountEvent();
    Serial.println("[demo] fake cry started");
  }
  if (crying && now - cryStart >= 25000) {
    crying = false;
    Serial.println("[demo] fake cry ended");
  }

  if (crying) actuatorsTriggerCry();  
  float score = crying ? 0.75f + random(0, 25) / 100.0f
                       : random(0, 30) / 100.0f;
  iotUpdateStatus(crying, score);
}

static void micTestLoop() {
  static int16_t buf[1024];
  if (!audioRecord(buf, 1024)) { Serial.println("[mic] no data - check wiring"); delay(500); return; }
  int peak = 0;
  for (int i = 0; i < 1024; i++) peak = max(peak, abs((int)buf[i]));
  int bars = map(constrain(peak, 0, 20000), 0, 20000, 0, 50);
  Serial.printf("peak %5d |", peak);
  for (int i = 0; i < bars; i++) Serial.print('#');
  Serial.println();
}

// el mic baz so lama el mic yesma3 ay clipping hay activate
static void brokenLoop() {
  static int16_t buf[1024];
  static uint32_t ignoreUntil = 2000;  

  if (!audioRecord(buf, 1024, actuatorsUpdate)) {
    Serial.println("[mic] no data - check wiring");
    delay(500);
    return;
  }

  if (actuatorsActive()) {
    ignoreUntil = millis() + SERVO_SETTLE_MS + 500;
    iotUpdateStatus(true, 1.0f);
    return;
  }
  iotUpdateStatus(false, 0.0f);
  if (millis() < ignoreUntil) return;

  long sum = 0;
  for (int i = 0; i < 1024; i++) sum += buf[i];
  int mean = sum / 1024;
  int peak = 0;
  for (int i = 0; i < 1024; i++) peak = max(peak, abs(buf[i] - mean));

  if (peak > SOUND_TRIGGER_PEAK) {
    Serial.printf("[broken] sound! peak=%d\n", peak);
    cryEvents++;
    iotCountEvent();
    actuatorsTriggerCry();
  }
}

// normal mode
static void normalLoop() {
  if (!audioRecord(classifierBuffer(), classifierWindowSize(), actuatorsUpdate)) {
    Serial.println("[audio] no data from mic - check wiring / pins");
    delay(500);
    return;
  }

  Prediction p;
  if (!classifierRun(p)) return;

  bool isCry = (p.cryScore >= CRY_THRESHOLD);
  cryStreak = isCry ? cryStreak + 1 : 0;

  if (cryStreak >= CRY_CONSECUTIVE) {
    if (!actuatorsActive()) { cryEvents++; iotCountEvent(); }
    actuatorsTriggerCry();
  }

  iotUpdateStatus(actuatorsActive(), p.cryScore);

#if PRINT_EVERY_PREDICTION
  Serial.printf("[pred] top=%s (%.2f) | cry=%.2f | streak=%d | mouth=%s\n",
                p.topLabel, p.topScore, p.cryScore, cryStreak,
                actuatorsActive() ? "OPEN" : "closed");
#endif
}

void loop() {
  handleSerial();
  actuatorsUpdate();
#if RUN_MODE == MODE_SERVO_TEST
  servoTestLoop();
#elif RUN_MODE == MODE_LED_TEST
  ledTestLoop();
#elif RUN_MODE == MODE_BOTH_TEST
  bothTestLoop();
#elif RUN_MODE == MODE_IOT_DEMO
  iotDemoLoop();
#elif RUN_MODE == MODE_MIC_TEST
  micTestLoop();
#elif RUN_MODE == MODE_BROKEN
  brokenLoop();
#else
  normalLoop();
#endif
}