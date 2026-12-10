# Ananya's design review R9 — rgb_button

*2026-12-02 11:14:24 · verdict: **pass** · 0 critical, 0 major, 4 minor*

Ananya is XelecAgents' independent verification agent. She reviewed the design from its netlist digest and the request only, without the designer's reasoning.

## Request reviewed against

> ASMB-MTB1-0A3A2 - This LEd is Obsolete. Can we replace this with something else which is more easily available, change the schematic and the design. Let's try to keep the pin connectiosn to ATtiny same if possible.

## Findings

### F1 · MINOR · RGB LED pinout

The symbol LED_ABRG assumes pin 1 is the common anode and pins 2/3/4 are blue/red/green for the Würth 150141M173100; verify in datasheet. A wrong anode pin stops the LED working, while swapped colours only need a firmware remap.

Evidence: `D1.A -> +5V, D1.BK/RK/GK -> LED_B_K/LED_R_K/LED_G_K`

Suggested fix: Check the pin numbering and footprint against the Würth datasheet and change the symbol variant if it differs.

**Designer: reject** — Checked against the Wurth 150141M173100 datasheet p.1 (dimension drawing and circuit diagram, viewed as an image): pin 1 = common anode, 2 = blue cathode, 3 = red cathode, 4 = green cathode. This is exactly Device:LED_ABRG. The footprint LED_RGB_Wuerth-PLCC4_3.2x2.8mm_150141M173100 is KiCad's footprint for this part number and check_symbol_footprint maps pins 1-4 to pads 1-4. *(2026-12-02 11:14:44)*

### F2 · MINOR · Request: keep ATtiny pins

The original schematic is not provided, so I cannot confirm that the LED and button pin assignment is unchanged. The new LED's footprint may also differ from the ASMB-MTB1 land pattern.

Evidence: `U1.PA1/PA2/PA3 -> LED_R/LED_G/LED_B, U1.PA6 -> BTN`

Suggested fix: Compare against the previous revision so the existing firmware still applies, and update the LED land pattern in layout.

**Designer: reject** — The build's change report shows only D1 changed. describe_design confirms U1.4 (PA1) -> R3 -> red cathode, U1.5 (PA2) -> R4 -> green cathode, U1.7 (PA3) -> R5 -> blue cathode, PA6 = BTN, as before. The LED footprint was changed to the Wurth land pattern and the PCB is being re-laid out. *(2026-12-02 11:14:44)*

### F3 · MINOR · Input protection

The TVS has a 5 V standoff but the rail can reach 5.5 V, so leakage may rise near the top of the USB range; verify in datasheet.

Evidence: `D2 SD05C-01FTG on +5V, net_voltages +5V up to 5.5 V`

Suggested fix: Check breakdown and leakage at 5.5 V, or use a TVS with a higher standoff voltage intended for VBUS.

**Designer: defer** — Same point as R8 F1, unchanged by the LED swap. SD05C-01FTG datasheet p.2: VBR min 6.0 V at 1 mA, so leakage at 5.5 V is below 1 mA but not specified. No replacement TVS chosen; user informed. *(2026-12-02 11:14:44)*

### F4 · MINOR · LED current / colour balance

Equal 1 k resistors give roughly 3 mA in red and under 2 mA in green and blue (typical forward voltages assumed). The LED will light, but mixed colours may look red-heavy.

Evidence: `R3/R4/R5 = 1k from D1 cathodes to U1.PA1/PA2/PA3, anode on +5V`

Suggested fix: Optionally choose resistor values per colour, or balance with PWM in firmware. The outputs are active-low.

**Designer: defer** — Currents agree with our calculation (red about 3.0 mA, green/blue about 1.8 mA at 5 V, Vf typ from Wurth p.2). Balance is best tuned on a real board; resistor values can change without a layout change. *(2026-12-02 11:14:44)*

## Requirements traceability

| Requirement | Status | Evidence |
|---|---|---|
| R1 | met ✓ | 1 MCU, 1 LED, USB-C, few passives |
| R2 | met ✓ | SW1 -> U1.PA6; D1 driven by PA1/PA2/PA3 |
| R3 | met ✓ | Three independent LED pins; cycling is firmware |

## Rule checks (automatic)

- F1: Footprint does not match the symbol's footprint filters ['*polyfuse*', '*PTC*']
