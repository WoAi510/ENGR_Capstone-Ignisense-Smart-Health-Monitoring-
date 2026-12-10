1. README.md
<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/diagrams/ignisense-architecture-dark.svg">
    <img src="docs/diagrams/ignisense-architecture-light.svg" alt="Ignisense system architecture" width="900">
  </picture>
</p>

# Ignisense

**Smart health monitoring for firefighters.** Team 4 senior capstone in Intelligent Systems Engineering at Indiana University Bloomington (Fall 2026).

Ignisense is a small wearable that tracks a firefighter's heart rate and body temperature. It also tracks motion and the air temperature around them. The data goes over LoRa to a laptop at the command post. A live dashboard there shows each firefighter's status and raises alerts. LoRa works inside buildings with no cell towers or Wi-Fi.

> Status: working prototype of each subsystem. The dashboard and alert logic run end to end on simulated LoRa packets. The ML model runs on the Heltec board. Live sensor-to-dashboard integration is planned for the spring semester.

## How it works

Data moves one way. It starts at the sensors on the firefighter and ends at the dashboard.

1. **Chest module.** An AD8232 ECG front end read by an Arduino Nicla Sense ME. It sends heart rate over BLE.
2. **Clip-on module.** A thermocouple and a small MCU. It sends ambient temperature over BLE.
3. **Back module.** A Heltec WiFi LoRa 32 V4 (ESP32-S3) with an IMU and a body temperature sensor. It packs every reading into one 14-byte packet.
4. **ML event detection.** An INT8 neural network on the ESP32-S3 flags falls and stopped motion. It also flags heat stress.
5. **LoRa link.** The back module sends about one packet per second at 915 MHz. Alerts go out right away.
6. **Receiver node.** A second Heltec V4 passes each packet to the laptop over USB serial.
7. **Base station software.** Python decodes each packet and applies the alert rules. It logs everything to SQLite and serves a Dash dashboard at `http://127.0.0.1:8050`.

The wearable has no local alarm. Firefighters already carry a PASS device. Ignisense alerts show up on the dashboard.

## Repository layout

```
ignisense/
├── README.md
├── requirements.txt
├── .gitignore
├── docs/
│   ├── objectives.md          # goals, metrics and constraints
│   ├── packet-format.md       # the 14-byte LoRa packet
│   ├── results.md             # test and simulation results
│   ├── team.md                # roles and subsystems
│   ├── archify.md             # how the diagram is made
│   └── diagrams/
│       ├── ignisense.architecture.json
│       ├── ignisense-architecture-light.svg
│       └── ignisense-architecture-dark.svg
├── base-station/              # Python receiver and dashboard
├── firmware/
│   ├── transmitter/           # Heltec V4 LoRa sender (wearable side)
│   ├── receiver/              # Heltec V4 LoRa receiver (command post)
│   ├── ml-inference/          # firefighter_model.h and preprocessing headers
│   └── chest-ecg/             # Nicla Sense ME + AD8232 sketch
├── ml/                        # synthetic data, training and INT8 export
└── hardware/
    └── enclosure/             # pod CAD and thermal model
```

## Base station quick start

The base station needs Python 3.10 or newer. No radio hardware is needed for a test run.

```bash
cd base-station
python -m venv .venv
source .venv/bin/activate        # Windows: .venv\Scripts\activate
pip install -r ../requirements.txt

# Terminal 1: three simulated firefighters
python lora_receiver.py --fake 3

# Terminal 2: the dashboard
python dashboard.py
```

Open `http://127.0.0.1:8050` in a browser. Run `python export_log.py` to write the log to CSV after a session.

### Base station files

| File | Job |
| --- | --- |
| `lora_receiver.py` | Reads each serial line from the receiver board |
| `lora_packet.py` | Decodes the packet and rejects bad length or bad checksum |
| `alerts.py` | Holds every threshold and the fall latch |
| `db.py` | Writes values and alert levels to `sensors.db` with one timestamp |
| `dashboard.py` | Reads the database every 0.5 s and draws the tiles |
| `export_log.py` | Turns the database into CSV files |
| `lora_fake_radio.py` | Sends the same serial lines as the real receiver (test only) |

The dashboard never talks to the receiver. It only reads the database. A slow screen can't make the receiver miss a packet.

## Alert rules

| Channel | WARNING | CRITICAL / ALARM |
| --- | --- | --- |
| Heart rate | Above 120 or below 50 BPM for 10 s | Same range for 30 s |
| Body temperature | Above 101.3 °F for 10 s | Same for 30 s |
| Ambient temperature | 150 °C and up | 250 °C and up (5 °C hysteresis) |
| Motion | Peak above 3 g = POSSIBLE FALL | Still 20 s = PRE-ALERT and still 30 s = ALARM |
| Any sensor | | Silent for 5 s = NO SIGNAL (gray tile) |

These thresholds are placeholders. The client still has to confirm them.

## Key results

| What we measured | Target | Result |
| --- | --- | --- |
| Alert shown on screen | 1 s or less | Mean 231 ms and 366 ms over two runs (max 454 ms) |
| Readings logged | 100% | 1648 of 1648 |
| Simulated falls shown | All | 8 of 8 |
| INT8 model accuracy (synthetic test set) | | 92.6% (Float32 was 93.3%) |
| INT8 model size | Under 32 KiB | 27.85 KiB |
| On-board inference time | Under 400 ms | 2.319 ms on the Heltec V4 |
| Back module runtime (calculated) | 8 h or more | 11 to 16 h (8.4 h worst case) |
| Pod bay at 300 °C for 60 s (model) | 60 °C or less | 45 °C |

More detail lives in [docs/results.md](docs/results.md).

## Hardware

| Part | Role |
| --- | --- |
| Heltec WiFi LoRa 32 V4 (x2) | Wearable controller and command post receiver |
| Arduino Nicla Sense ME | Chest module processor |
| SparkFun AD8232 (SEN-12650) | ECG front end |
| Adafruit SHT45 | Temperature and humidity in the pod |
| Rokland 3.7 V 1100 mAh Li-Po | Back module battery |
| Thermocouple | Ambient temperature on the clip-on module |

## Team

| Name | Subsystem |
| --- | --- |
| Sydney Schena | Project coordinator. Data logging and LoRa dashboard |
| Anthony Bellahcen | System manager |
| Jaiden Medina | System manager. Embedded ML and wireless |
| Nate Foulk | Presentation manager. Power and data visualization |
| Emma Day | Report manager. Sensor integration (ECG) |
| Ramiro Toledo | Prototype integrator. LoRa link and ML integration |
| Wonseok Choi | Prototype integrator. Pod enclosure and thermal protection plus V&V |

**Clients:** Dr. Suha Lasassmeh and Dr. Adel Alhalawini (Rose-Hulman Institute of Technology).

## Next steps

- Connect the Heltec receiver by USB and run the dashboard on real packets.
- Test two or more wearables at once and measure real packet loss.
- Revise the pod to 5 mm aerogel and 2 mm PCM. Then run the 160 °C oven test.
- Run Pan-Tompkins QRS detection on real ECG and check it against a Polar strap.
- Collect real sensor data and retrain the ML model.
- Confirm all alert thresholds with the client.

## Safety note

Ignisense is a student prototype. It has not been tested in live fire. It does not replace a PASS device or any certified safety gear.
