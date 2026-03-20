#include "adaptive_array.h"
#include "app_config.h"
#include "gcc_phat.h"
#include "localization.h"
#include "motor_control.h"
#include "spi_capture.h"
#include "uart_output.h"

#include <math.h>
#include <stddef.h>

static float estimate_distance_proxy(int16_t frame[SENSOR_COUNT][FRAME_SIZE])
{
    float energy = 0.0f;
    for (uint32_t ch = 0U; ch < SENSOR_COUNT; ++ch)
    {
        for (uint32_t i = 0U; i < FRAME_SIZE; ++i)
        {
            float s = (float)frame[ch][i];
            energy += s * s;
        }
    }

    energy /= (float)(SENSOR_COUNT * FRAME_SIZE);
    float rms = sqrtf(energy) + 1e-3f;

    float dist = 45.0f / rms;
    if (dist < DISTANCE_EST_MIN_M)
    {
        dist = DISTANCE_EST_MIN_M;
    }
    if (dist > DISTANCE_EST_MAX_M)
    {
        dist = DISTANCE_EST_MAX_M;
    }
    return dist;
}

static void App_Init(void)
{
    SPICapture_Init();
    UARTOutput_Init();
    MotorControl_Init();
}

void App_MainLoop(void)
{
    static int initialized = 0;
    static adaptive_array_state_t array_state;
    static array_geometry_t geometry;

    int16_t frame[SENSOR_COUNT][FRAME_SIZE];
    tdoa_result_t tdoa;
    localization_result_t loc;
    motor_command_t motors;

    if (!initialized)
    {
        AdaptiveArray_Init(&array_state, INITIAL_SPACING_M);
        Localization_Init(&geometry, array_state.current_spacing_m);
        App_Init();
        initialized = 1;
    }

    if (SPICapture_ReadFrame(frame) != 0)
    {
        return;
    }

    if (GCCPHAT_Estimate(frame, SAMPLE_RATE_HZ, MAX_LAG_SAMPLES, &tdoa) != 0)
    {
        return;
    }

    float dist = estimate_distance_proxy(frame);
    float spacing = AdaptiveArray_Update(&array_state, dist, tdoa.confidence);
    Localization_UpdateGeometry(&geometry, spacing);

    if (Localization_Solve(tdoa.tdoa_s, &geometry, array_state.filtered_distance_m, &loc) != 0)
    {
        return;
    }

    loc.confidence = tdoa.confidence;
    UARTOutput_SendLocalization(&loc);

    MotorControl_FromDistance(loc.distance_m, &motors);
    MotorControl_Apply(&motors);
}

int main(void)
{
    while (1)
    {
        App_MainLoop();
    }

    return 0;
}
