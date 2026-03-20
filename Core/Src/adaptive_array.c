#include "adaptive_array.h"

#include <math.h>
#include <stddef.h>

static float clampf(float x, float lo, float hi)
{
    if (x < lo)
    {
        return lo;
    }
    if (x > hi)
    {
        return hi;
    }
    return x;
}

void AdaptiveArray_Init(adaptive_array_state_t* state, float initial_spacing_m)
{
    if (state == NULL)
    {
        return;
    }

    state->current_spacing_m = clampf(initial_spacing_m, MIN_SPACING_M, MAX_SPACING_M);
    state->filtered_distance_m = 1.0f;
}

float AdaptiveArray_Update(adaptive_array_state_t* state, float measured_distance_m, float confidence)
{
    if (state == NULL)
    {
        return INITIAL_SPACING_M;
    }

    float dist = clampf(measured_distance_m, DISTANCE_EST_MIN_M, DISTANCE_EST_MAX_M);
    state->filtered_distance_m =
        (1.0f - DISTANCE_FILTER_ALPHA) * state->filtered_distance_m + DISTANCE_FILTER_ALPHA * dist;

    float conf = clampf(confidence, 0.0f, 1.0f);

    float norm = (state->filtered_distance_m - DISTANCE_EST_MIN_M) /
                 (DISTANCE_EST_MAX_M - DISTANCE_EST_MIN_M + 1e-6f);
    norm = clampf(norm, 0.0f, 1.0f);

    float target_spacing = MIN_SPACING_M + (MAX_SPACING_M - MIN_SPACING_M) * norm;
    float alpha = 0.05f + 0.35f * conf;
    state->current_spacing_m += alpha * (target_spacing - state->current_spacing_m);
    state->current_spacing_m = clampf(state->current_spacing_m, MIN_SPACING_M, MAX_SPACING_M);

    return state->current_spacing_m;
}
