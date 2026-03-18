// =====================================================
//   RetroESP32 — BLE Gamepad Firmware  v2.0
//   By fidhul_official | Zorift
//   github.com/fidhul-official
//
//   Built with:
//     · ESP32-BLE-Gamepad  (lemmingDev)
//     · NimBLE-Arduino     (h2zero)
//     · arduino-esp32      (Espressif)  v2.x
//
//   LED codes:
//     Fast blink  (200ms)  = advertising / waiting to pair
//     Slow pulse (1200ms)  = connected, idle
//     Solid ON             = any button held
//     Double blink         = START triggered
//     Triple blink         = SELECT triggered
//     3 quick blinks       = just connected
// =====================================================

#define USE_NIMBLE
#include <BleGamepad.h>

BleGamepad bleGamepad("RetroESP32", "fidhul_official", 100);
BleGamepadConfiguration config;

// -------- PINS --------
#define UP_PIN           T0
#define DOWN_PIN         T3
#define LEFT_PIN         T9
#define RIGHT_PIN        T8
#define A_PIN            T5
#define B_PIN            T7
#define X_PIN            T6
#define Y_PIN            T4
#define START_SELECT_PIN 19
#define LED_PIN          2

// -------- TUNING --------
#define TOUCH_THRESHOLD  40
#define LONG_PRESS_MS    600
#define LOOP_DELAY_MS    8
#define DEBOUNCE_MS      12

// -------- BUTTON IDs --------
#define BTN_A      BUTTON_1
#define BTN_B      BUTTON_2
#define BTN_X      BUTTON_3
#define BTN_Y      BUTTON_4
#define BTN_START  BUTTON_5
#define BTN_SELECT BUTTON_6

// =====================================================
//   LED SUBSYSTEM
// =====================================================
struct LedController {
  bool          ledState    = false;
  unsigned long timer       = 0;
  bool          blinkActive = false;
  uint8_t       blinkCount  = 0;
  uint8_t       blinkTarget = 0;
  uint16_t      blinkDelay  = 80;

  void triggerBlink(uint8_t times) {
    blinkTarget  = times * 2;
    blinkCount   = 0;
    blinkActive  = true;
    timer        = millis();
    ledState     = false;
    digitalWrite(LED_PIN, LOW);
  }

  void update(bool anyButtonHeld) {
    unsigned long now = millis();

    if (blinkActive) {
      if (now - timer >= blinkDelay) {
        timer = now;
        if (blinkCount < blinkTarget) {
          ledState = !ledState;
          digitalWrite(LED_PIN, ledState);
          blinkCount++;
        } else {
          blinkActive = false;
          ledState    = false;
          digitalWrite(LED_PIN, LOW);
          timer = now;
        }
      }
      return;
    }

    if (!bleGamepad.isConnected()) {
      if (now - timer >= 200) {
        timer    = now;
        ledState = !ledState;
        digitalWrite(LED_PIN, ledState);
      }
      return;
    }

    if (anyButtonHeld) {
      if (!ledState) {
        digitalWrite(LED_PIN, HIGH);
        ledState = true;
      }
      timer = now;
      return;
    }

    if (now - timer >= 1200) {
      timer    = now;
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
    }
  }
};

LedController led;

// =====================================================
//   DEBOUNCE
// =====================================================
struct Button {
  bool          state      = false;
  bool          last       = false;
  unsigned long lastChange = 0;

  bool update(bool raw) {
    unsigned long now = millis();
    if (raw != last) { lastChange = now; last = raw; }
    if ((now - lastChange) >= DEBOUNCE_MS && state != last) {
      state = last;
      return true;
    }
    return false;
  }
};

Button bUp, bDown, bLeft, bRight;
Button bA, bB, bX, bY;

// =====================================================
//   HELPERS
// =====================================================
void updateHat() {
  bool u = bUp.state, d = bDown.state;
  bool l = bLeft.state, r = bRight.state;
  signed char hat = HAT_CENTERED;
  if      (u && l) hat = HAT_UP_LEFT;
  else if (u && r) hat = HAT_UP_RIGHT;
  else if (d && l) hat = HAT_DOWN_LEFT;
  else if (d && r) hat = HAT_DOWN_RIGHT;
  else if (u)      hat = HAT_UP;
  else if (d)      hat = HAT_DOWN;
  else if (l)      hat = HAT_LEFT;
  else if (r)      hat = HAT_RIGHT;
  bleGamepad.setHat1(hat);
}

void handleBtn(Button& btn, bool raw, uint8_t id) {
  if (btn.update(raw)) {
    btn.state ? bleGamepad.press(id) : bleGamepad.release(id);
  }
}

bool anyHeld() {
  return bUp.state || bDown.state || bLeft.state || bRight.state ||
         bA.state  || bB.state   || bX.state    || bY.state;
}

// =====================================================
//   GLOBALS
// =====================================================
bool          wasConnected = false;
unsigned long ssTime       = 0;
bool          ssHeld       = false;
bool          ssSent       = false;

// =====================================================
//   SETUP
// =====================================================
void setup() {
  Serial.begin(115200);
  Serial.println("[RetroESP32] Booting...");
  Serial.println("[RetroESP32] By fidhul_official | Zorift");

  pinMode(START_SELECT_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  config.setAutoReport(false);
  config.setButtonCount(6);
  config.setHatSwitchCount(1);
  config.setWhichAxes(false, false, false, false, false, false, false, false);
  config.setControllerType(CONTROLLER_TYPE_GAMEPAD);
  config.setVid(0x045E);
  config.setPid(0x028E);
  config.setModelNumber("1.0");
  config.setSoftwareRevision("2.0");
  config.setSerialNumber("ZORIFT-001");

  bleGamepad.begin(&config);
  Serial.println("[RetroESP32] Advertising...");
}

// =====================================================
//   MAIN LOOP
// =====================================================
void loop() {
  if (!bleGamepad.isConnected()) {
    if (wasConnected) {
      Serial.println("[BLE] Disconnected - re-advertising...");
      wasConnected = false;
    }
    led.update(false);
    delay(50);
    return;
  }

  if (!wasConnected) {
    Serial.println("[BLE] Connected!");
    wasConnected = true;
    led.triggerBlink(3);
  }

  bool rawUp    = touchRead(UP_PIN)    < TOUCH_THRESHOLD;
  bool rawDown  = touchRead(DOWN_PIN)  < TOUCH_THRESHOLD;
  bool rawLeft  = touchRead(LEFT_PIN)  < TOUCH_THRESHOLD;
  bool rawRight = touchRead(RIGHT_PIN) < TOUCH_THRESHOLD;
  bool rawA     = touchRead(A_PIN)     < TOUCH_THRESHOLD;
  bool rawB     = touchRead(B_PIN)     < TOUCH_THRESHOLD;
  bool rawX     = touchRead(X_PIN)     < TOUCH_THRESHOLD;
  bool rawY     = touchRead(Y_PIN)     < TOUCH_THRESHOLD;

  bool dpadChanged = false;
  if (bUp.update(rawUp))       dpadChanged = true;
  if (bDown.update(rawDown))   dpadChanged = true;
  if (bLeft.update(rawLeft))   dpadChanged = true;
  if (bRight.update(rawRight)) dpadChanged = true;
  if (dpadChanged) updateHat();

  handleBtn(bA, rawA, BTN_A);
  handleBtn(bB, rawB, BTN_B);
  handleBtn(bX, rawX, BTN_X);
  handleBtn(bY, rawY, BTN_Y);

  bool pinActive = (digitalRead(START_SELECT_PIN) == LOW);

  if (pinActive && !ssHeld) {
    ssTime = millis();
    ssHeld = true;
    ssSent = false;
  }

  if (ssHeld && !ssSent && (millis() - ssTime >= LONG_PRESS_MS)) {
    bleGamepad.press(BTN_START);
    bleGamepad.sendReport();
    delay(80);
    bleGamepad.release(BTN_START);
    bleGamepad.sendReport();
    ssSent = true;
    led.triggerBlink(2);
    Serial.println("[BTN] START");
  }

  if (!pinActive && ssHeld) {
    if (!ssSent) {
      bleGamepad.press(BTN_SELECT);
      bleGamepad.sendReport();
      delay(80);
      bleGamepad.release(BTN_SELECT);
      bleGamepad.sendReport();
      led.triggerBlink(3);
      Serial.println("[BTN] SELECT");
    }
    ssHeld = false;
    ssSent = false;
  }

  bleGamepad.sendReport();
  led.update(anyHeld());
  delay(LOOP_DELAY_MS);
}
