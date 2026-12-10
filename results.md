# Results

All numbers below come from the final report (December 2026). Most results use simulated data. Live sensor-to-dashboard tests are still planned.

## Dashboard and logging

Three simulated firefighters sent packets for 315 s with 5% loss set on purpose.

| Measure | Target | Result | Status |
| --- | --- | --- | --- |
| Alert shown on screen | 1 s or less | Mean 231 ms and 366 ms (max 454 ms) over 37 changes | Met |
| Dashboard refresh | 1 Hz or more | 2 Hz after the merge | Met |
| Readings logged | 100% | 1648 of 1648 with no gaps | Met |
| Lost data shown | 5 s or less | Tiles turn gray (NO SIGNAL) when a writer stops | Met |
| Valid packets | | 684 with 0 rejected | |
| Packet loss seen | About 5% | 32 lost (4.5%) | |
| Falls shown | All | 8 of 8 | Met |

WARNING showed up 10 to 12 s after a value left its range. CRITICAL showed up 30 to 31.5 s after. The small delay comes from the 1.3 s gap between simulated packets.

### Alert changes in one merged run

| Time (s) | Channel | New level | Check |
| --- | --- | --- | --- |
| 61.1 | Ambient | WARNING | 154.8 °C ≥ 150 °C |
| 73.3 | Ambient | CRITICAL | 250.3 °C ≥ 250 °C |
| 78.3 | Motion | POSSIBLE FALL | Peak 4.2 g > 3 g |
| 99.7 | Motion | PRE-ALERT | Still 20.3 s ≥ 20 s |
| 109.8 | Motion | ALARM | Still 30.5 s ≥ 30 s |
| 121.0 | Ambient | WARNING | 236.0 °C < 245 °C (hysteresis) |
| 129.1 | Ambient | NORMAL | 141.5 °C < 145 °C (hysteresis) |

## Embedded ML

The model is a small MLP. Its input is a 50 x 9 window (2 s at 25 Hz). It has hidden layers of 48 and 24 units and 22924 parameters. It sorts each window into one of four classes:

| Class | State |
| --- | --- |
| 0 | Normal activity |
| 1 | Fall candidate |
| 2 | Stopped or abnormal |
| 3 | Heat stress candidate |

We trained it on 6000 synthetic windows (4000 train and 1000 validation plus 1000 test).

| Metric | Float32 | INT8 |
| --- | --- | --- |
| Test accuracy | 93.3% | 92.6% |
| Macro F1 | 93.36% | 92.69% |
| Model size | | 27.85 KiB |

Fall candidates had the best recall (96.4%). Stopped or abnormal had the lowest (88.8%). A golden-vector test on the Heltec V4 matched the Python output (class 2 with score 0.9961). Inference took 2.319 ms.

These scores come from synthetic data. They do not show real-world detection accuracy.

## Power (calculated)

| Module | Cell | Average current | Runtime | Recharge |
| --- | --- | --- | --- | --- |
| Back | 1100 mAh | 55 to 80 mA | 11 to 16 h (8.4 h worst) | 2.75 h |
| Chest | About 200 mAh | 3 to 10 mA | 16 h or more | 2.5 h |
| Clip-on | About 300 mAh | 5 to 20 mA | 12 h or more | 2.5 h |

Runtime uses `t_run = 0.8 C / I_avg`. Recharge uses `t_charge = 1.25 C / I_charge`. These still need bench measurement.

## Pod thermal model

The pod measures 134.2 x 37 x 17.5 mm. It weighs about 66 g with the electronics.

| Case | Bay temperature | Pass at 60 °C? |
| --- | --- | --- |
| 300 °C for 60 s with 2.5 mm aerogel and 1 mm PCM | 45 °C | Yes |
| 160 °C for 15 min with gear and the current stack | 104 °C | No |
| 160 °C for 15 min with gear plus 5 mm aerogel and 2 mm PCM | 45 °C | Yes (next revision) |

## LoRa bench test

| Test | Result |
| --- | --- |
| Polar H7 heart rate over LoRa (Meshtastic) | Every line delivered |
| Second node signal | SNR 6.25 dB |
| Two Heltec boards (sender and receiver) | Packets counted on both OLEDs |
