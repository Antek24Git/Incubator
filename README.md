# Incubator (WIP)

> Hardware bring-up is waiting on the PTC heater and DHT22; firmware compiles but final testing is blocked on those parts.

## Snapshot
- Four-digit seven-seg driven with `SevSegShift` + 74HC595.
- Temperature/humidity from the DHT sensor on `A0` (set `DHT_TYPE` to `DHT22` when it arrives).
- Alarm input on `A1` drives the Megalovania buzzer on `D13`.
- Heat and airflow are switched through a 4-channel relay board powered by spliced 12 v psu

## Parts
- Arduino Uno/Nano (5 V logic)
- DHT22 + 4.7-10 kOhm pull-up on data
- 4-digit common-anode 7-seg display + 74HC595
- Passive buzzer on `D13`
- 4-channel relay board (5 V input)
- PTC heater (12 V) with inline fuse
- Fans: 40 mm Noctua PWM fan (humidity circulation), PTC blower fan (for heater airflow)
- 12 V supply sized for heater + fans, plus buck/linear down to 5 V for the MCU

## Pin Map (matches `incubator.ino`)
- DHT data: `A0`
- Alarm trigger: `A1` (active low)
- Buzzer: `D13`
- Shift register: DS `D4`, STCP `D5`, SHCP `D6`
- Digit selects: `D12`, `D11`, `D10`, `D9`
- Relay channels: CH1 heater on `D8`, CH2 humidity fan (Noctua) on `D2`, CH3 PTC fan on `D3`, CH4 spare

## Wiring (relay-only)

### Common
- Relay board VCC -> 5V; GND -> common ground with Arduino and 12 V supply.
- Keep JD-VCC jumper in place (standard low-current relay modules).
- Each load gets its own inline fuse on the 12 V feed.

### DHT22
- VCC -> 5V
- DATA -> `A0` with 4.7-10 kOhm pull-up to 5V
- GND -> GND

### CH1 - PTC heater (on/off)
- `D8` -> CH1 IN
- 12V+ -> inline fuse -> CH1 COM
- CH1 NO -> heater +
- Heater - -> 12V-
- Grounds shared between Arduino, relay, and 12 V supply

### CH2 - Noctua 40 mm PWM fan (humidity circulation)
- `D2` -> CH2 IN
- 12V+ -> small fuse -> CH2 COM
- CH2 NO -> fan red (+)
- Fan black (-) -> 12V-
- Fan blue (PWM) leave open or tie to 5V for full speed; tach (yellow) unused. Relay simply powers the fan on/off.

### CH3 - PTC fan (heater airflow)
- `D3` -> CH3 IN
- 12V+ -> fuse -> CH3 COM
- CH3 NO -> fan +
- Fan - -> 12V-

### CH4 - spare
- Leave IN floating or tied high; wire later as needed.

### 7-seg + 74HC595
- DS `D4`, STCP `D5`, SHCP `D6`
- 74HC595 outputs -> segments a-g + DP through ~220 Ohm resistors
- Digit anodes -> `D12`, `D11`, `D10`, `D9`
- Brightness via `sevseg.setBrightness` in code

## Build / Upload
- Use Arduino IDE/CLI; install Adafruit DHT sensor library and `SevSegShift`.
- In [`incubator.ino`](/C:/Users/antek/CLionProjects/Incubator/incubator.ino), set `DHT_TYPE` to `DHT22` when that sensor is connected.
- Upload and open Serial Monitor at 9600 baud to watch temperature/humidity.

## Next steps
- Set safe temperature/humidity bands and tie them to relay control.
- Add relay hysteresis once the heater is in hand to avoid chatter.
- Add logging (SD/serial) for incubation tracking.
