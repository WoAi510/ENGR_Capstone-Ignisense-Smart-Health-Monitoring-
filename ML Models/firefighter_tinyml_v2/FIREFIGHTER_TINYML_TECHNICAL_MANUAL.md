# FIREFIGHTER SMART HEALTH MONITORING SYSTEM
## TinyML Technical Architecture and Engineering Manual

**Project:** Firefighter Smart Health Monitoring System
**Reference MCU:** ESP32-S3
**Neural Network:** INT8 Multi-Layer Perceptron
**Model Version:** 0.2.0-synthetic
**Generated:** 2026-12-08 00:19 UTC
**Status:** Research and proof-of-concept only

---

# 1. Executive Summary

This project develops a microcontroller-based monitoring system
that analyzes firefighter movement, physiological measurements,
and environmental temperature.

The reference system combines a six-axis IMU, an ECG-based
heart rate sensor, a skin-contact temperature sensor, an ambient
temperature sensor, ESP32-S3, TensorFlow Lite Micro, and a
LoRa communications subsystem.

The machine-learning classifier identifies four categories:

0. Normal Activity
1. Fall Candidate
2. Stopped Motion with Abnormal Vitals
3. Heat Stress Candidate

The model evaluates two-second sensor windows at an effective
25 Hz IMU sampling frequency.

**Safety limitation:** All current training and evaluation
data are synthetic. The model is not validated for deployment
as a life-safety device.

Unconsciousness cannot be diagnosed from the available
signals alone. Heat illness also cannot be diagnosed
reliably from heart rate, skin temperature, and ambient
temperature measurements in a two-second window.

The system must treat these predictions as preliminary
event candidates.

---

# 2. System Requirements

## 2.1 Functional Requirements

The system should:

- Acquire three-axis acceleration.
- Acquire three-axis angular velocity.
- Acquire ECG-derived heart rate estimates.
- Acquire skin-contact temperature and ambient temperature in degrees Celsius.
- Identify invalid and unreliable biometric estimates.
- Synchronize sensor readings onto a common time base.
- Build and classify overlapping sensor windows.
- Evaluate model outputs with a separate safety supervisor.
- Support local warning indicators and a manual distress input.
- Transmit compact event messages over LoRa.
- Record and report sensor and communication faults.

## 2.2 Nonfunctional Requirements

The final implementation should be:

- Computationally bounded.
- Memory-efficient.
- Robust against transient disturbances.
- Resilient to communication loss.
- Reproducible across software versions.
- Observable through diagnostic logs.
- Testable using known sensor recordings.

Preliminary team targets include event detection latency under
2 seconds, sensor reporting latency under 300 ms, LoRa alert
delivery above 95 percent, and communication range of at least
50 m. The timing boundaries and event-specific observation
periods must be defined and validated experimentally.

These are design targets, not measured hardware results. Longer
observation periods may be needed for inactivity and heat stress.

---

# 3. Reference Hardware Architecture

## 3.1 ESP32-S3

The ESP32-S3 is the reference compute platform.

Its responsibilities include:

- Sensor-interface management.
- Timestamp generation.
- Sample buffering.
- Acquisition of processed ECG-derived heart rate and temperature readings.
- Sensor-quality validation.
- Input normalization and quantization.
- TensorFlow Lite Micro inference.
- Event verification and alert management.
- Communications scheduling and diagnostics.

Actual memory availability depends on the selected
ESP32-S3 board, module, firmware, and configuration.

## 3.2 Six-Axis IMU

The IMU provides:

- Ax, Ay, Az in units of g.
- Gx, Gy, Gz in degrees per second.

The reference model uses 25 Hz input data.

The physical sensor may operate at a higher acquisition rate,
followed by appropriate anti-alias filtering and downsampling.

Calibration must account for axis definitions, offsets,
scale factors, and installation orientation.

## 3.3 ECG and Temperature Sensors

The ECG front end measures cardiac electrical activity from
electrodes. Heart rate is estimated from the filtered ECG signal.

The skin-contact temperature sensor measures local skin temperature.
The ambient temperature sensor measures temperature at its installation
location, independently of the skin-contact sensor.

The firmware must implement or integrate algorithms for:

- ECG acquisition, filtering, and heartbeat estimation.
- Skin and ambient temperature acquisition and calibration.
- Electrode contact and temperature sensor placement assessment.
- Signal-quality and motion-artifact assessment.
- Stale measurement and sensor-fault detection.

The reference machine-learning model accepts ECG-derived heart
rate, skin temperature, and ambient temperature, not raw ECG samples.

The reference block diagram routes processed heart rate and ambient
temperature to the main ESP32 over BLE, while the local IMU and
skin temperature sensor use local sensor interfaces.

Sensor placement, accuracy, response time, and performance must
be evaluated under representative protective equipment and safe,
controlled operating conditions. Skin temperature is not equivalent
to core body temperature.

## 3.4 LoRa Communications

LoRa is intended for compact event notification and periodic
processed sensor telemetry, not continuous transmission of
full-rate raw sensor data.

The device should transmit relevant event metadata,
including the device identifier, event category,
severity, timestamp, and sensor-quality indicators.

The actual packet layout must account for radio configuration,
payload limits, duty-cycle restrictions, security,
and available gateway infrastructure.

---

# 4. Data Acquisition and Sensor Fusion

## 4.1 Sampling Frequency

The model uses:

- IMU effective sampling rate: 25 Hz.
- Window length: 50 samples.
- Window duration: 2.00 seconds.
- Window hop: 10 samples.
- Nominal inference interval: 0.40 seconds.

## 4.2 Sliding Window

A ring buffer stores the most recent 50 samples.

After 10 new samples arrive, the system constructs
another overlapping analysis window.

The overlap permits frequent evaluation without requiring
the model to operate on an entirely new two-second segment.

## 4.3 Physiological and Environmental Sensor Alignment

Heart rate estimates and temperature measurements may update
less frequently than inertial measurements.

For each IMU sample, firmware may associate the most recent
valid heart rate, skin temperature, and ambient temperature
measurements with the sample timestamp.

This is called zero-order hold.

Held measurements must retain their source timestamps.

A value that has exceeded its allowable age must be marked
stale rather than treated as a valid current measurement.

The synthetic model uses approximately one-second updates for
heart rate and both temperature channels. Actual sensor update
rates and allowable measurement ages must be validated.

## 4.4 Validity and Missing Measurements

The revised nine-feature model does not include
explicit sensor-validity channels.

Invalid or stale sensor measurements should therefore trigger a
separate quality or degraded-operation state in firmware.

Do not silently substitute zero for an unavailable HR
or temperature measurement and interpret the result normally.

A subsequent model revision should evaluate adding
quality flags, signal age, and missing-data indicators.

---

# 5. Input Features

| Index | Feature | Unit |
|---|---|---|
| 0 | Ax | g |
| 1 | Ay | g |
| 2 | Az | g |
| 3 | Gx | deg/s |
| 4 | Gy | deg/s |
| 5 | Gz | deg/s |
| 6 | HeartRate | bpm |
| 7 | SkinTemp | deg C |
| 8 | AmbientTemp | deg C |

The input tensor is:

    [1, 50, 9]

Sensor feature order must remain identical between
training and embedded inference.

---

# 6. Synthetic Data Generation

## 6.1 Dataset Sizes

Training samples per class: 1000
Validation samples per class: 250
Test samples per class: 250

Total training windows: 4000
Total validation windows: 1000
Total test windows: 1000

## 6.2 Simulated Conditions

Normal activity contains multiple movement modes,
including walking, crawling, working, and brief pauses.

It also contains occasional impact-like disturbances
without a corresponding sustained orientation change.

Fall examples contain a brief acceleration impulse,
rapid angular velocity, and a change in gravity orientation.

Stopped-motion examples contain very low movement variability
and potentially abnormal biometric patterns.

Heat-stress-candidate examples contain sustained exertion
patterns combined with elevated heart-rate estimates and
simulated skin and ambient temperature distributions. These
distributions are simulation assumptions, not operational or
medical alert thresholds.

## 6.3 Synthetic Domain Limitations

The simulator is not a validated representation of
firefighting exposure or human physiology.

The four classes are artificially balanced.

Training and test samples use independently seeded
generators but share the same synthetic assumptions.

The current data do not contain realistic session-level
dependencies, long-term physiological trends, or
independent real-world operating environments.

Synthetic accuracy must not be used as an estimate
of actual event-detection performance.

---

# 7. Preprocessing

## 7.1 Standardization

Each feature is standardized with:

    z = (x - mean) / standard_deviation

The scaler is fitted using training data only.

## 7.2 Scaler Parameters

| Feature | Training Mean | Training Standard Deviation |
|---|---:|---:|
| Ax | 0.0029894 | 0.4534062 |
| Ay | 0.0012882 | 0.3957485 |
| Az | 0.8064653 | 0.3054374 |
| Gx | 0.0485851 | 22.0688782 |
| Gy | 0.0068060 | 22.2298965 |
| Gz | 0.0406601 | 22.1034985 |
| HeartRate | 127.1509094 | 39.9737434 |
| SkinTemp | 35.0292206 | 2.2701714 |
| AmbientTemp | 52.1902695 | 19.0065250 |

## 7.3 Embedded Consistency

The ESP32 must use the exact parameters recorded above.

It must also preserve:

- The feature measurement units.
- Sensor-axis definitions.
- Feature ordering.
- Temporal sample ordering.
- Window dimensions.

Incorrect preprocessing may produce incorrect predictions
even when the TensorFlow Lite Micro model is functioning.

---

# 8. Neural Network Architecture

The reference model uses the following architecture:

    Input: 50 x 9
          |
        Flatten
          |
      Dense(48, ReLU)
          |
      Dense(24, ReLU)
          |
      Dense(4, Softmax)

Total trainable parameters: 22924

## 8.1 Rationale

The MLP provides a small, reproducible baseline.

Flattening converts the fixed-size temporal window
into a vector of 450 values.

The dense layers learn combinations of inertial and
physiological and environmental information across the full window.

The Softmax layer produces four class scores.

## 8.2 Limitations

The network does not explicitly model arbitrarily long
temporal dependencies.

It may be sensitive to temporal alignment and orientation
changes outside its synthetic training distribution.

Its classification scores are not necessarily calibrated
probabilities of real-world emergencies.

A compact 1D-CNN is a reasonable alternative architecture
for later benchmarking.

---

# 9. Training Configuration

Optimizer: Adam
Learning rate: 0.001
Maximum epochs: 30
Batch size: 64
Loss: Sparse categorical cross-entropy
Early stopping: Validation loss

The best validation-loss weights are restored
after early stopping.

---

# 10. Model Evaluation

## 10.1 Float32 Synthetic Performance

Accuracy: 0.93300
Macro F1-score: 0.93362

## 10.2 INT8 Synthetic Performance

Accuracy: 0.92600
Macro F1-score: 0.92690

## 10.3 INT8 Confusion Matrix

Rows are true synthetic classes.
Columns are predicted classes.

| True Class | Normal | Fall | Stopped | Heat Candidate |
|---|---:|---:|---:|---:|
| Normal | 225 | 0 | 18 | 7 |
| Fall | 7 | 241 | 0 | 2 |
| Stopped/Abnormal | 28 | 0 | 222 | 0 |
| Heat Stress Candidate | 12 | 0 | 0 | 238 |

## 10.4 Interpretation

These results quantify performance on the current
synthetic distribution only.

A trustworthy safety-oriented evaluation will require:

- Independent real sensor recordings.
- Subject-disjoint and session-disjoint test splits.
- Representative equipment and movement conditions.
- Event-level sensitivity.
- False alerts per operating hour.
- Detection latency.
- Failure analysis for invalid sensors.
- Performance across users and conditions.

---

# 11. Full INT8 Quantization

## 11.1 Quantization Method

The model is converted using:

    tf.lite.Optimize.DEFAULT

A representative dataset of normalized training samples
is used to calibrate activation ranges.

The converter enforces integer-only built-in operations
and INT8 input/output tensors.

## 11.2 Quantization Equation

    q = clamp(
        round(x / scale) + zero_point,
        -128,
        127
    )

## 11.3 Input Quantization Parameters

Input scale: 0.1226804480
Input zero point: -2

## 11.4 Output Quantization Parameters

Output scale: 0.0039062500
Output zero point: -128

## 11.5 Model Size

INT8 FlatBuffer size: 28520 bytes
INT8 FlatBuffer size: 27.85 KiB

The FlatBuffer size does not represent total firmware RAM use.

---

# 12. ESP32-S3 Firmware Architecture

## 12.1 Firmware Tasks

Recommended logical tasks:

1. IMU acquisition.
2. ECG-derived heart rate and temperature acquisition.
3. Sensor-quality monitoring.
4. Timestamp alignment.
5. Ring-buffer maintenance.
6. Model preprocessing.
7. INT8 inference.
8. Temporal event verification.
9. Local indication and LoRa communications.
10. Logging, diagnostics, and watchdog handling.

Tasks may be combined or separated depending on
actual timing and resource constraints.

## 12.2 Ring Buffer

The sensor ring buffer holds the most recent 50
time-aligned samples.

Each sample contains 9 floating-point features,
before quantization.

A 50 x 9 float32 buffer occupies
1,800 bytes,
excluding metadata and alignment overhead.

The INT8 model input requires
450 bytes.

## 12.3 Inference Sequence

1. Collect new samples.
2. Verify sensor timestamps and validity.
3. Detect when the next window hop is complete.
4. Read the latest 50 samples in chronological order.
5. Normalize each feature.
6. Quantize to INT8.
7. Invoke the TensorFlow Lite Micro interpreter.
8. Read the four output scores.
9. Update the temporal event supervisor.
10. Trigger appropriate local or remote actions.

## 12.4 Tensor Arena

The runtime needs a tensor arena for intermediate
allocations and operator working memory.

Arena size must be determined from actual execution
on the selected ESP32-S3 board.

Allocation failures, inference errors, and resource
exhaustion must be handled as system faults.

---

# 13. Edge Verification and False-Alarm Prevention

## 13.1 General Principle

Neural-network inference does not directly equal
an operational emergency declaration.

Each prediction enters a separate verification layer.

## 13.2 Confidence Threshold Analysis

The quantized model is evaluated using synthetic validation data,
not the held-out test set, across 75 confidence thresholds from
0.25 to 0.99 for each abnormal event class.

Precision, recall, and false-positive rate are calculated for
class-specific one-versus-rest decisions. These scores support
preliminary threshold selection but do not establish operational
alert thresholds or calibrated emergency probabilities.

Physiological thresholds, confidence thresholds, persistence,
and recovery criteria require representative real sensor data
and consultation with fire department personnel and relevant experts.

## 13.3 Fall Verification

A fall candidate should be corroborated by physical
evidence, such as:

- Sudden high acceleration.
- Abrupt angular velocity.
- Change in body orientation.
- Abnormal post-event movement.

The system should preserve an impact-event latch,
because subsequent windows may no longer contain
the original impact.

Controlled testing should also include deliberate
crawling, kneeling, dropping equipment, and impacts
without a genuine fall.

## 13.4 Inactivity Verification

A two-second absence of movement is not evidence
of unconsciousness.

The system should evaluate inactivity over a
much longer configurable period.

Normal resting and stationary work must be
distinguished from suspicious inactivity.

Abnormal biometric readings require independent
sensor-quality validation.

No combination of these signals alone can reliably
confirm unconsciousness.

## 13.5 Heat-Stress Candidate Verification

Two-second sensor windows cannot confirm sustained
heat illness.

The supervisor should analyze longer-term trends,
including:

- Heart-rate trajectories.
- Activity intensity.
- Recovery behavior.
- Skin temperature and ambient temperature trends.
- Sensor signal quality.

Physiological thresholds must be validated rather
than assumed universal.

Skin temperature is not a direct measurement of core body temperature.
Neither skin temperature nor ambient temperature alone can establish
or exclude heat illness.

## 13.6 Hysteresis

A practical supervisor may require different
conditions for entering and clearing a warning state.

Example design:

    Enter candidate state at threshold A.
    Maintain state until sustained recovery.
    Clear using a separate recovery criterion.

The thresholds and durations are engineering
parameters requiring empirical tuning.

## 13.7 Persistent Alerts

Confirmed events should be latched until an
appropriate acknowledgment or clear procedure.

A single subsequent normal prediction must not
automatically cancel an emergency notification.

## 13.8 Missing Sensor Data

Invalid readings must be handled independently.

Do not interpret missing biometric data as
evidence that a firefighter is healthy.

Sensor faults should produce a visible diagnostic
state and an appropriate degraded-monitoring response.

---

# 14. LoRa Communication Design

## 14.1 Communication Strategy

The ESP32 should perform inference locally.

LoRa should transmit compact event records and periodic processed
sensor telemetry rather than continuous raw motion or ECG streams.

## 14.2 Example Event Payload

Suggested logical fields:

- Protocol version.
- Device identifier.
- Event sequence number.
- Event timestamp.
- Event type.
- Alert severity.
- Model confidence score.
- Sensor-validity flags.
- Relevant processed sensor readings (heart rate, motion summary,
  skin temperature, and ambient temperature).
- Battery status.
- Message integrity information.

Actual packet lengths must be calculated using
the selected radio configuration and protocol.

## 14.3 Reliability Considerations

The communications layer should consider:

- Message acknowledgments.
- Retransmission limits.
- Sequence numbers.
- Duplicate detection.
- Link-health monitoring.
- Gateway availability.
- Local alarms when disconnected.
- Authentication and replay protection.

LoRa connectivity must not be treated as guaranteed.

---

# 15. Verification and Testing Plan

## 15.1 Software Verification

Verify:

- Exact input tensor shape.
- Feature ordering.
- Normalization coefficients.
- Input quantization.
- Output dequantization.
- TensorFlow Lite operator compatibility.
- Numerical agreement between Python and ESP32.

## 15.2 Hardware Verification

Measure:

- Sensor sample timing and jitter.
- ECG-derived heart rate and temperature measurement validity.
- Inference execution duration.
- Tensor-arena utilization.
- Total RAM and flash consumption.
- Battery-current consumption.
- Communication range and packet loss.
- Watchdog recovery behavior.

## 15.3 Activity Scenarios

Include controlled recordings of:

- Walking.
- Crawling.
- Running.
- Stair climbing.
- Carrying equipment.
- Stationary work.
- Resting.
- Kneeling and bending.
- Accidental bumps.
- Equipment drops.
- Controlled fall demonstrations.
- ECG electrode detachment and temperature sensor faults.
- Communication interruptions.

Do not deliberately induce unconsciousness,
dangerous heat exposure, or medical emergencies
to generate training data.

## 15.4 Evaluation Metrics

Measure event-level:

- Sensitivity.
- Precision.
- False alerts per hour.
- Detection latency.
- Recovery behavior.
- Failure-to-alert conditions.
- Sensor-fault detection.

Metrics should be reported across independent
participants, sessions, and operating environments.

---

# 16. Transition to Real Sensor Data

## 16.1 Data Recording Format

Each raw recording should contain:

    timestamp
    ax
    ay
    az
    gx
    gy
    gz
    heart_rate
    skin_temp
    ambient_temp
    hr_valid
    skin_temp_valid
    ambient_temp_valid
    activity_label
    session_id
    participant_id

Additional raw ECG, sensor timestamps, and signal-quality data
should be preserved when available and permitted by approved
data collection and privacy requirements.

## 16.2 Retraining Process

Once real data are available:

1. Review sensor quality and calibration.
2. Build labeled chronological sessions.
3. Partition sessions and participants.
4. Form fixed-size overlapping windows.
5. Fit normalization using training data only.
6. Train or fine-tune the model.
7. Select thresholds using validation data.
8. Quantize the final model.
9. Test on an untouched real-world dataset.
10. Verify firmware and model consistency.

## 16.3 Model Evolution

Candidate future improvements:

- Compact 1D convolutional architecture.
- Orientation-invariant derived motion features.
- Explicit sensor-validity indicators.
- Multi-second and multi-minute context features.
- Humidity and cumulative environmental exposure features.
- Longer-term skin temperature trends and independently validated
  core-temperature estimation, if appropriate.
- Separate fall and physiological-risk models.
- Temporal state estimation.
- Real-world domain adaptation.

All design changes should be measured against
the baseline model and documented.

---

# 17. Deployment Artifacts

The pipeline produces:

- firefighter_model_int8.tflite
- firefighter_model.h
- firefighter_preprocessing.h
- firefighter_float32.keras
- model_metadata.json
- model_operators.txt, if operator inspection is available
- golden_test_vector.json
- FIREFIGHTER_TINYML_TECHNICAL_MANUAL.md

The golden test vector contains a raw input window,
the corresponding quantized tensor, and expected
TensorFlow Lite output scores.

It supports cross-platform preprocessing and inference checks.

---

# 18. Engineering Acceptance Checklist

- [ ] Real sensors integrated.
- [ ] Sensor sampling verified.
- [ ] Biometric estimates validated.
- [ ] Missing-data handling implemented.
- [ ] Feature preprocessing matches Python.
- [ ] INT8 model loads on ESP32-S3.
- [ ] Tensor arena allocated successfully.
- [ ] Golden test vector passes.
- [ ] Inference latency measured.
- [ ] False-alarm supervisor implemented.
- [ ] Emergency latch and acknowledgment implemented.
- [ ] LoRa delivery and fault handling tested.
- [ ] Independent real-world validation completed.
- [ ] Deployment risk assessment reviewed.

---

# 19. References

1. TensorFlow / LiteRT post-training quantization:
   https://github.com/tensorflow/tensorflow/blob/master/tensorflow/lite/g3doc/performance/post_training_quantization.md

2. TensorFlow Lite Micro:
   https://github.com/tensorflow/tflite-micro

3. Espressif ESP-TFLite-Micro:
   https://github.com/espressif/esp-tflite-micro

4. Espressif ESP-NN:
   https://github.com/espressif/esp-nn

5. Analog Devices AD8232:
   https://www.analog.com/en/products/ad8232.html

---

# 20. Final Engineering Assessment

The current implementation establishes a complete
nine-feature synthetic-data TinyML proof of concept.

It demonstrates dataset generation, preprocessing,
model training, quantitative evaluation,
full INT8 quantization, and model export.

It does not demonstrate real-world firefighter
emergency-detection accuracy or life-safety reliability.

The next development milestone is to integrate
real sensors with the ESP32-S3, reproduce Python
preprocessing exactly, verify INT8 inference,
and collect representative recordings for validation. All participant
data collection must follow course privacy and consent requirements,
and testing must remain within approved, controlled conditions.

**Document status: Synthetic prototype — not approved
for operational life-safety use.**
