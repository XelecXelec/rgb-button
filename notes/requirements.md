# Requirements — rgb_button

*Version 1 · 2026-12-02 01:50:44 · from user message*

Simplest possible board: one push button and one RGB LED; each press lights the LED in a colour different from the previous press.

| ID | Priority | Category | Requirement | Value | Source |
|---|---|---|---|---|---|
| R1 | must | other | Build the simplest board you can. |  | user message |
| R2 | must | other | One button that when pressed, lights up an RGB LED. |  | user message |
| R3 | must | other | Every time the button is pressed, the colour is different from the last time. |  | user message |

## Open questions

- **Q1** How is the board powered? — *why:* Blue and green LED dice need about 3 V forward voltage (typical for this LED class, not yet checked against the datasheet), which a 3 V coin cell can barely supply; this decides the power block.
  - **Answer:** USB-C 5 V (power only)
- **Q2** SMD or through-hole parts? — *why:* Decides the MCU (ATtiny202 SOIC-8 vs ATtiny85 DIP-8), the programming header and board size.
  - **Answer:** SMD (ATtiny202, SOIC-8)
- **Q3** Does the LED stay lit after a press, or light only while the button is held? — *why:* Firmware only - no hardware change.
  - **Answer:** Stays lit in the new colour until the next press
- **P1v1** How should the board be powered?
  - **Answer:** USB-C 5 V (power only)
- **P2v1** SMD or through-hole parts?
  - **Answer:** SMD (ATtiny202, SOIC-8)

## Assumptions

- No board size, layer count or fab constraints were set: 2-layer board, auto size, top-side parts.
- A small microcontroller is used because 'a different colour on every press' needs state; a discrete counter would take more parts.
