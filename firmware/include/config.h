// rgb_button - user settings
#pragma once

// Button must be stable for this long before a change is accepted (ms).
// The hardware RC filter (R6/R7/C3) is only about 0.1 ms / 1 ms, so this is the real debounce.
#define DEBOUNCE_MS 20

// 0 = LED is off after power-up and lights on the first press.
// 1 = LED shows the first colour as soon as the board is powered.
#define START_LIT 0

// The preliminary ATtiny202 datasheet contradicts itself on which package pin is PA1 and which is PA2.
// If red and green come out swapped on the real board, set this to 1 and re-flash.
#define SWAP_RED_GREEN 0
