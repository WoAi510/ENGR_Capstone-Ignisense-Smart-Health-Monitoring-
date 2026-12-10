
#ifndef FIREFIGHTER_PREPROCESSING_H_
#define FIREFIGHTER_PREPROCESSING_H_

#include <stdint.h>
#include <math.h>

constexpr int FF_WINDOW_SIZE = 50;
constexpr int FF_N_FEATURES = 9;
constexpr int FF_WINDOW_HOP = 10;

// Feature order:
// Ax, Ay, Az, Gx, Gy, Gz, HeartRate, SkinTemp, AmbientTemp
//
// Acceleration: g
// Gyroscope: degrees/second
// Heart Rate: bpm
// Skint Temperature: degrees Celsius
// Ambient Temperature: degrees Celsius

static constexpr float FF_MEAN[FF_N_FEATURES] = {
    0.0029894195f, 0.00128822657f, 0.806465328f, 0.0485850722f, 0.00680597778f, 0.0406600647f, 127.150909f, 35.0292206f, 52.1902695f
};

static constexpr float FF_STD[FF_N_FEATURES] = {
    0.453406245f, 0.395748496f, 0.305437416f, 22.0688782f, 22.2298965f, 22.1034985f, 39.9737434f, 2.2701714f, 19.006525f
};

static constexpr float FF_INPUT_SCALE =
    0.122680448f;

static constexpr int FF_INPUT_ZERO =
    -2;

static inline int8_t ff_preprocess(
    float raw,
    int feature
) {
    float z = (raw - FF_MEAN[feature])
              / FF_STD[feature];

    float q = roundf(z / FF_INPUT_SCALE)
              + FF_INPUT_ZERO;

    if (q > 127.0f) q = 127.0f;
    if (q < -128.0f) q = -128.0f;

    return (int8_t)q;
}

#endif
