#ifndef LOCALIZATION_H
#define LOCALIZATION_H

#include <stdint.h>
#include "app_config.h"

typedef struct
{
    float x;
    float y;
    float z;
} vec3f_t;

typedef struct
{
    vec3f_t position_m;
    vec3f_t direction;
    float distance_m;
    float confidence;
} localization_result_t;

typedef struct
{
    vec3f_t sensor_pos[SENSOR_COUNT];
} array_geometry_t;

void Localization_Init(array_geometry_t* geom, float spacing_m);
void Localization_UpdateGeometry(array_geometry_t* geom, float spacing_m);
int32_t Localization_Solve(
    const float tdoa_s[SENSOR_COUNT - 1],
    const array_geometry_t* geom,
    float distance_m,
    localization_result_t* out);

#endif
