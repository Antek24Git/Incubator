# Incubator (WIP)

> Firmware and hardware are in transition. `incubator.ino` is the current working sketch; heater/fan/turner control below is the planned wiring I am adding next.

The main body is reused from a gutted Chinese incubator whose original temperature control failed.
Any spacers or adapters needed for fitment will be 3D printed.

## Current Firmware Status
- Four-digit seven-seg display driven with `SevSegShift` + `74HC595`.
- Temperature/humidity read from the DHT sensor on `D7`.
- Passive buzzer on `D13`; the old alarm trigger input is disabled for now.
- Main sketch currently displays temperature/humidity and logs sensor reads to Serial.
- Heater MOSFET control, humidity fan PWM, relay outputs, and egg turner control are planned but not yet implemented in `incubator.ino`.

## Parts
- Arduino Uno/Nano (5 V logic)
- DHT22 sensor + 4.7-10 kOhm pull-up on data
- 4-digit common-anode 7-seg display + 74HC595 shift register
- Passive buzzer on `D13`
- 4-channel relay board (5 V input)
- 4N35 optocoupler for heater gate isolation
- Logic-level NMOS for heater low-side switching
- PTC heater (12 V) with inline fuse
- 40 mm Noctua PWM fan for humidity circulation
- PTC blower fan for heater airflow
- Egg turner motor
- 12 V supply sized for heater + fans, plus buck/linear down to 5 V for the MCU

## Planned Soldered Hardware
- I intend to solder the `74HC595`, 4-digit seven-seg display, `4N35`, one `100 uF 50 V` electrolytic capacitor, two `104` caps, one `2N2222` NPN transistor, two output rails, and two buttons onto a proto shield.
- The two buttons are planned for `alarm silence` and `hatching period`.

## Current Pin Map (`incubator.ino`)
- DHT data: `D7`
- Buzzer: `D13`
- Shift register: DS `D4`, STCP `D5`, SHCP `D6`
- Digit selects: `D12`, `D11`, `D10`, `D9`

## Planned Pin Map
- Heater MOSFET gate PWM: `D3` through `4N35`
- Humidity fan PWM control: `D2`
- Humidity fan power relay: `A0`
- PTC blower fan power relay: `A1`
- Egg turner relay: `A2`

## Planned Wiring

### Heater (MOSFET low-side, PWM/PID)
- `D3` -> series resistor (50-220 ohm) -> `4N35` LED -> GND.
- `4N35` transistor collector -> MOSFET gate; emitter -> GND.
- Add ~100 kOhm gate pull-down from MOSFET gate to GND.
- MOSFET source -> GND.
- MOSFET drain -> heater negative.
- Fused `12V+` -> heater positive.
- Arduino GND, MOSFET source, and supply ground must be common.
- Choose a logic-level, low-Rds(on) MOSFET sized for heater current; heatsink as needed.

### Relay-Driven Loads
- Relay board VCC -> 5V; relay board GND -> common ground.
- Humidity fan: relay input `A0`; `12V+` -> fuse -> relay COM -> relay NO -> fan red (+); fan black (-) -> `12V-`; fan blue PWM -> `D2`; tach unused.
- PTC blower fan: relay input `A1`; `12V+` -> fuse -> relay COM -> relay NO -> fan positive; fan negative -> `12V-`.
- Egg turner: relay input `A2`; `12V+` -> fuse -> relay COM -> relay NO -> turner motor positive; motor negative -> `12V-`.

### DHT22
- VCC -> 5V
- DATA -> `D7` with 4.7-10 kOhm pull-up to 5V
- GND -> GND

### 7-Seg + 74HC595
- DS `D4`, STCP `D5`, SHCP `D6`
- `74HC595` outputs -> segments a-g + DP through ~220 ohm resistors
- Digit anodes -> `D12`, `D11`, `D10`, `D9`

## NMOS Test Wiring
![Tinkercad NMOS test](docs/images/tinkercad-nmos.png)
[Open image](/C:/Users/antek/CLionProjects/Incubator/docs/images/tinkercad-nmos.png)

This is a separate bring-up sketch for the heater MOSFET path on `D3`.
- Arduino `D3` drives the `4N35` LED through a series resistor.
- The `4N35` transistor pulls the MOSFET gate.
- The MOSFET is wired low-side: source to GND, drain to load negative, load positive to supply positive.
- Add a gate pull-down and a flyback diode if the load is inductive.
- [`nmos_low_side_test.ino`](/C:/Users/antek/CLionProjects/Incubator/nmos_low_side_test.ino) currently ramps `D3` from 0 to 255 over about 10 seconds, holds for 5 seconds, ramps back down over about 10 seconds, waits 5 seconds, then repeats.

## Build / Upload
- Use Arduino IDE/CLI and install Adafruit DHT sensor library plus `SevSegShift`.
- [`incubator.ino`](/C:/Users/antek/CLionProjects/Incubator/incubator.ino) is still set to `DHT11`; switch `DHT_TYPE` to `DHT22` when that sensor is actually connected.
- Open Serial Monitor at 9600 baud for `incubator.ino`.
- Open Serial Monitor at 115200 baud for [`nmos_low_side_test.ino`](/C:/Users/antek/CLionProjects/Incubator/nmos_low_side_test.ino).

## Next Steps
- Implement heater PID control on `D3`.
- Add relay output pin definitions and control logic for `A0`, `A1`, and `A2`.
- Add humidity fan PWM control on `D2`.
- Add thermal/current protection for the heater MOSFET path.
- Add logging for incubation tracking and PID tuning.
