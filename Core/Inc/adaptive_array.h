#ifndef ADAPTIVE_ARRAY_H
#define ADAPTIVE_ARRAY_H

#include <stdint.h>
#include "app_config.h"

typedef struct
{
    float current_spacing_m;
    float filtered_distance_m;
} adaptive_array_state_t;

void AdaptiveArray_Init(adaptive_array_state_t* state, float initial_spacing_m);
float AdaptiveArray_Update(adaptive_array_state_t* state, float measured_distance_m, float confidence);

#endif
