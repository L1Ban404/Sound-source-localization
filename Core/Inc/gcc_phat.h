#ifndef GCC_PHAT_H
#define GCC_PHAT_H

#include <stdint.h>
#include "app_config.h"

typedef struct
{
    int32_t lag_samples[SENSOR_COUNT - 1];
    float tdoa_s[SENSOR_COUNT - 1];
    float confidence;
} tdoa_result_t;

int32_t GCCPHAT_Estimate(
    int16_t frame[SENSOR_COUNT][FRAME_SIZE],
    float sample_rate_hz,
    uint32_t max_lag,
    tdoa_result_t* out);

#endif
