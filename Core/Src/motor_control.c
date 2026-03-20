#include "motor_control.h"

#include <stddef.h>

static uint16_t clamp_u16(int32_t x, uint16_t lo, uint16_t hi)
{
    if (x < (int32_t)lo)
    {
        return lo;
    }
    if (x > (int32_t)hi)
    {
        return hi;
    }
    return (uint16_t)x;
}

void MotorControl_Init(void)
{
    /* Replace with STM32 timer/PWM initialization. */
}

void MotorControl_FromDistance(float distance_m, motor_command_t* cmd)
{
    if (cmd == NULL)
    {
        return;
    }

    float norm = (distance_m - DISTANCE_EST_MIN_M) /
                 (DISTANCE_EST_MAX_M - DISTANCE_EST_MIN_M + 1e-6f);
    if (norm < 0.0f)
    {
        norm = 0.0f;
    }
    if (norm > 1.0f)
    {
        norm = 1.0f;
    }

    int32_t span = (int32_t)MOTOR_PWM_MAX - (int32_t)MOTOR_PWM_MIN;
    int32_t base = (int32_t)MOTOR_PWM_MIN + (int32_t)(norm * (float)span);

    for (uint32_t i = 0U; i < MOTOR_COUNT; ++i)
    {
        int32_t offset = (int32_t)((i % 2U == 0U) ? 25 : -25);
        cmd->pwm[i] = clamp_u16(base + offset, MOTOR_PWM_MIN, MOTOR_PWM_MAX);
    }
}

void MotorControl_Apply(const motor_command_t* cmd)
{
    if (cmd == NULL)
    {
        return;
    }

    /* Map cmd->pwm[0..5] to TIMx CHy outputs on your STM32 target. */
    (void)cmd;
}
