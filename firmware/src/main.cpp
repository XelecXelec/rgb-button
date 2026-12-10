// rgb_button - one button steps an RGB LED through 7 colours.
// Every press shows a colour different from the previous one; the LED stays lit until the next press.
//
// Hardware (from the schematic, see include/board_pins.h):
//   PIN_BTN    button, active LOW. External 10k pull-up (R6), 1k series (R7), 100nF (C3).
//   PIN_LED_R  red cathode through 1k   - LED on = pin LOW (common anode on +5V)
//   PIN_LED_G  green cathode through 1k - LED on = pin LOW
//   PIN_LED_B  blue cathode through 1k  - LED on = pin LOW
//   PIN_UPDI   programming pin - never touched here.

#include <Arduino.h>
#include "port_names.h"   // maps PA1.. used by board_pins.h onto the core's PIN_PA1..
#include "board_pins.h"
#include "config.h"

#if SWAP_RED_GREEN
static const uint8_t LED_RED_PIN   = PIN_LED_G;
static const uint8_t LED_GREEN_PIN = PIN_LED_R;
#else
static const uint8_t LED_RED_PIN   = PIN_LED_R;
static const uint8_t LED_GREEN_PIN = PIN_LED_G;
#endif
static const uint8_t LED_BLUE_PIN  = PIN_LED_B;

// Colour bits
static const uint8_t C_RED   = 0x01;
static const uint8_t C_GREEN = 0x02;
static const uint8_t C_BLUE  = 0x04;

// The sequence. Neighbouring entries (including last -> first) are always different.
static const uint8_t COLOURS[] = {
  C_RED,
  C_GREEN,
  C_BLUE,
  C_RED | C_GREEN,            // yellow
  C_GREEN | C_BLUE,           // cyan
  C_RED | C_BLUE,             // magenta
  C_RED | C_GREEN | C_BLUE    // white
};
static const uint8_t COLOUR_COUNT = sizeof(COLOURS) / sizeof(COLOURS[0]);

static uint8_t colourIndex = 0;      // next colour to show

// Debounce state
static bool stablePressed = false;   // accepted button state
static bool lastRawPressed = false;  // last sampled state
static uint8_t stableCount = 0;      // ms the raw state has been unchanged
static unsigned long lastSampleMs = 0;

static void showColour(uint8_t bits) {
  // Active low: LOW turns a channel on.
  digitalWrite(LED_RED_PIN,   (bits & C_RED)   ? LOW : HIGH);
  digitalWrite(LED_GREEN_PIN, (bits & C_GREEN) ? LOW : HIGH);
  digitalWrite(LED_BLUE_PIN,  (bits & C_BLUE)  ? LOW : HIGH);
}

static void nextColour() {
  showColour(COLOURS[colourIndex]);
  colourIndex++;
  if (colourIndex >= COLOUR_COUNT) {
    colourIndex = 0;
  }
}

void setup() {
  // Drive the outputs HIGH (LED off) before making them outputs, so the LED does not flash at power-up.
  digitalWrite(LED_RED_PIN, HIGH);
  digitalWrite(LED_GREEN_PIN, HIGH);
  digitalWrite(LED_BLUE_PIN, HIGH);
  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);
  pinMode(LED_BLUE_PIN, OUTPUT);
  showColour(0);

  // External pull-up R6 is fitted, so a plain input is enough.
  pinMode(PIN_BTN, INPUT);

  // If the button is already held at power-up, wait for a release before counting a press.
  lastRawPressed = (digitalRead(PIN_BTN) == LOW);
  stablePressed = lastRawPressed;

#if START_LIT
  nextColour();
#endif
}

void loop() {
  unsigned long now = millis();
  if (now == lastSampleMs) {
    return;                       // sample once per millisecond
  }
  lastSampleMs = now;

  bool rawPressed = (digitalRead(PIN_BTN) == LOW);

  if (rawPressed != lastRawPressed) {
    lastRawPressed = rawPressed;  // still bouncing: restart the count
    stableCount = 0;
    return;
  }

  if (stableCount < DEBOUNCE_MS) {
    stableCount++;
    return;
  }

  if (rawPressed != stablePressed) {
    stablePressed = rawPressed;
    if (stablePressed) {
      nextColour();               // act once, on the press edge only
    }
  }
}
