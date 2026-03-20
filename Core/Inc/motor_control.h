#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <stdint.h>
#include "app_config.h"

typedef struct
{
    uint16_t pwm[MOTOR_COUNT];
} motor_command_t;

void MotorControl_Init(void);
void MotorControl_FromDistance(float distance_m, motor_command_t* cmd);
void MotorControl_Apply(const motor_command_t* cmd);

#endif
