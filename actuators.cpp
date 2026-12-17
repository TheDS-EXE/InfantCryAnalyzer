#include "actuators.h"
#include "config.h"
#include <ESP32Servo.h>

static Servo jaw;
static bool servoAttached = false;
static bool active        = false;
static bool ledOn         = false;
static bool waitDetach    = false;
static uint32_t holdUntil = 0, lastToggle = 0, closedAt = 0;

static void ledWrite(bool on) {
  ledOn = on;
  digitalWrite(PIN_LED, (on == LED_ACTIVE_HIGH) ? HIGH : LOW);
}

static void servoMove(int angle) {
  if (!servoAttached) {
    jaw.setPeriodHertz(50);
    jaw.attach(PIN_SERVO, SERVO_MIN_US, SERVO_MAX_US);
    servoAttached = true;
  }
  jaw.write(constrain(angle, 0, 180));
}

void actuatorsBegin() {
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  pinMode(PIN_LED, OUTPUT);
  ledWrite(false);
  servoMove(SERVO_CLOSED_ANGLE);
  closedAt   = millis();
  waitDetach = SERVO_DETACH_WHEN_IDLE;
}

static void stopCry() {
  active = false;
  ledWrite(false);
  servoMove(SERVO_CLOSED_ANGLE);
  closedAt   = millis();
  waitDetach = SERVO_DETACH_WHEN_IDLE;
  Serial.println("[act] mouth CLOSED");
}

void actuatorsTriggerCry() {
  uint32_t now = millis();
  holdUntil = now + CRY_HOLD_MS;
  if (!active) {
    active     = true;
    waitDetach = false;
    servoMove(SERVO_OPEN_ANGLE);
    lastToggle = now;
    ledWrite(true);
    Serial.println("[act] mouth OPEN, LED flashing");
  }
}

void actuatorsUpdate() {
  uint32_t now = millis();
  if (active) {
    if ((int32_t)(now - holdUntil) >= 0) {
      stopCry();
    } else if (now - lastToggle >= LED_FLASH_MS) {
      lastToggle = now;
      ledWrite(!ledOn);
    }
  } else if (waitDetach && (now - closedAt >= SERVO_SETTLE_MS)) {
    if (servoAttached) { jaw.detach(); servoAttached = false; }
    waitDetach = false;
  }
}

bool actuatorsActive() { return active; }

void actuatorsServoTo(int angle) { servoMove(angle); }
void actuatorsLedSet(bool on)    { ledWrite(on); }
