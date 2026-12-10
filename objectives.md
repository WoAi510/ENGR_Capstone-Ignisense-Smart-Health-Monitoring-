# Objectives and constraints

## Objectives

| Objective | Target | How we test it |
| --- | --- | --- |
| 1.1 Accurate vital signs | HR within ±5 BPM (40 to 200 BPM). Body temp within ±1 °C (25 to 42 °C) | Compare with a chest-strap HR monitor and a clinical thermometer |
| 1.2 Ambient and motion data | Ambient within ±2.2 °C up to 300 °C. 95% of falls and 30 s stillness detected | Lab heat source against a reference probe. Scripted fall trials |
| 1.3 Timely alerts | Alert at command post within 5 s | Timestamp the event and the alert on one clock |
| 1.4 Trustworthy alerts | At most 1 false alarm per 8 h shift. 95% of real events alerted | 8 h normal run plus scripted events |
| 2.1 Reliable communication | 95% of packets across two floors (and 50 m line of sight) | Count lost sequence numbers at fixed points |
| 2.2 Durable in heat | Run in 160 °C air for 15 min. Electronics stay at 60 °C or less after 300 °C for under 1 min | Lab oven with an internal thermocouple (no live fire) |
| 2.3 Lasts a mission | 8 h per charge for every module. Recharge in 3 h or less | Overnight drain test and a timed charge |
| 2.4 Safe for the wearer | Skin-side surfaces at 43 °C or less. Certified cells only. ECG on battery power | Surface thermocouple and parts inspection |
| 3.1 Complete record | 100% of readings and alerts saved with timestamps | Compare logged rows with sequence numbers |
| 3.2 After-action review | Export any incident to CSV in 1 min or less | Timed export by a teammate who did not build it |
| 4.1 Comfortable | Total worn mass 500 g or less. Put on in 60 s or less | Scale and timed donning over turnout gear |
| 4.2 Easy to read | A first-time user spots the alarmed firefighter in 5 s (4 of 5 users) | 5-person usability test |

## Priority

We ranked reliable operation first. A firefighter's life depends on it. Accurate monitoring came second since it is the core job of the device. User-centered design came third so a commander can act fast. Data management came last. It still matters but less than the other three.

## Constraints

| Constraint | Type | Source |
| --- | --- | --- |
| Prototype cost $300 or less | Budget | Client |
| Lab testing only with no live fire | Safety | Lab |
| Li-ion cells certified to IEC 62133-2 or UL 1642 with protection | Standards | Safety |
| FCC Part 15 for 915 MHz LoRa and 2.4 GHz BLE | Regulatory | U.S. law |
| Prototype and report done by end of course | Schedule | Course |
| Electronics at 60 °C or less after 1 min of 300 °C air | Environment | Client |
| Housing rated IP54 or better (TBD) | Environment | Client |
| No changes to certified PPE | Interface | Client |
| Total worn mass 500 g or less | Interface | Team |
| AES-128 or better on all radio data | Network | Security |
| No firefighter or volunteer data shared outside the team | Privacy | Safety |
