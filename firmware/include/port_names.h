// rgb_button - port-pin names for the generated board_pins.h
//
// board_pins.h (generated from the schematic) names the MCU pins PA0, PA1, ... as the schematic does.
// The Arduino core for the ATtiny202 (megaTinyCore) calls the same pins PIN_PA0, PIN_PA1, ...
// This header maps one onto the other. Include it after Arduino.h and before board_pins.h.
#pragma once

#include <Arduino.h>

#ifndef PA0
#define PA0 PIN_PA0
#endif
#ifndef PA1
#define PA1 PIN_PA1
#endif
#ifndef PA2
#define PA2 PIN_PA2
#endif
#ifndef PA3
#define PA3 PIN_PA3
#endif
#ifndef PA6
#define PA6 PIN_PA6
#endif
#ifndef PA7
#define PA7 PIN_PA7
#endif
