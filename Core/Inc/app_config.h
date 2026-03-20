#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include <stdint.h>

#define SENSOR_COUNT             (8U)
#define MOTOR_COUNT              (6U)
#define FRAME_SIZE               (256U)
#define SAMPLE_RATE_HZ           (48000.0f)
#define SOUND_SPEED_MPS          (343.0f)
#define MAX_LAG_SAMPLES          (48U)

#define ARRAY_CENTER_X           (0.0f)
#define ARRAY_CENTER_Y           (0.0f)
#define ARRAY_CENTER_Z           (0.0f)

#define INITIAL_SPACING_M        (0.040f)
#define MIN_SPACING_M            (0.020f)
#define MAX_SPACING_M            (0.120f)

#define DISTANCE_EST_MIN_M       (0.20f)
#define DISTANCE_EST_MAX_M       (6.00f)
#define DISTANCE_FILTER_ALPHA    (0.15f)

#define MOTOR_PWM_MIN            (1000U)
#define MOTOR_PWM_MAX            (2000U)
#define MOTOR_NEUTRAL_PWM        (1500U)

#endif
