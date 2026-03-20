#include "localization.h"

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

void Localization_Init(array_geometry_t* geom, float spacing_m)
{
    Localization_UpdateGeometry(geom, spacing_m);
}

void Localization_UpdateGeometry(array_geometry_t* geom, float spacing_m)
{
    if (geom == NULL)
    {
        return;
    }

    const float s = clampf(spacing_m, MIN_SPACING_M, MAX_SPACING_M);
    const float h = 0.5f * s;

    geom->sensor_pos[0] = (vec3f_t){-h, -h, 0.0f};
    geom->sensor_pos[1] = (vec3f_t){+h, -h, 0.0f};
    geom->sensor_pos[2] = (vec3f_t){+h, +h, 0.0f};
    geom->sensor_pos[3] = (vec3f_t){-h, +h, 0.0f};
    geom->sensor_pos[4] = (vec3f_t){-h, 0.0f, +h};
    geom->sensor_pos[5] = (vec3f_t){+h, 0.0f, +h};
    geom->sensor_pos[6] = (vec3f_t){0.0f, -h, -h};
    geom->sensor_pos[7] = (vec3f_t){0.0f, +h, -h};
}

static int32_t solve_3x3(float a[3][3], float b[3], float x[3])
{
    for (uint32_t i = 0U; i < 3U; ++i)
    {
        uint32_t piv = i;
        float max_abs = fabsf(a[i][i]);
        for (uint32_t r = i + 1U; r < 3U; ++r)
        {
            float v = fabsf(a[r][i]);
            if (v > max_abs)
            {
                max_abs = v;
                piv = r;
            }
        }

        if (max_abs < 1e-8f)
        {
            return -1;
        }

        if (piv != i)
        {
            for (uint32_t c = i; c < 3U; ++c)
            {
                float t = a[i][c];
                a[i][c] = a[piv][c];
                a[piv][c] = t;
            }
            float tb = b[i];
            b[i] = b[piv];
            b[piv] = tb;
        }

        float div = a[i][i];
        for (uint32_t c = i; c < 3U; ++c)
        {
            a[i][c] /= div;
        }
        b[i] /= div;

        for (uint32_t r = 0U; r < 3U; ++r)
        {
            if (r == i)
            {
                continue;
            }
            float f = a[r][i];
            for (uint32_t c = i; c < 3U; ++c)
            {
                a[r][c] -= f * a[i][c];
            }
            b[r] -= f * b[i];
        }
    }

    x[0] = b[0];
    x[1] = b[1];
    x[2] = b[2];
    return 0;
}

int32_t Localization_Solve(
    const float tdoa_s[SENSOR_COUNT - 1],
    const array_geometry_t* geom,
    float distance_m,
    localization_result_t* out)
{
    if ((tdoa_s == NULL) || (geom == NULL) || (out == NULL))
    {
        return -1;
    }

    float ata[3][3] = {{0.0f}};
    float atb[3] = {0.0f, 0.0f, 0.0f};

    const vec3f_t ref = geom->sensor_pos[0];

    for (uint32_t i = 1U; i < SENSOR_COUNT; ++i)
    {
        float ax = geom->sensor_pos[i].x - ref.x;
        float ay = geom->sensor_pos[i].y - ref.y;
        float az = geom->sensor_pos[i].z - ref.z;
        float bi = SOUND_SPEED_MPS * tdoa_s[i - 1U];

        ata[0][0] += ax * ax;
        ata[0][1] += ax * ay;
        ata[0][2] += ax * az;
        ata[1][0] += ay * ax;
        ata[1][1] += ay * ay;
        ata[1][2] += ay * az;
        ata[2][0] += az * ax;
        ata[2][1] += az * ay;
        ata[2][2] += az * az;

        atb[0] += ax * bi;
        atb[1] += ay * bi;
        atb[2] += az * bi;
    }

    float dir[3] = {0.0f, 0.0f, 1.0f};
    if (solve_3x3(ata, atb, dir) != 0)
    {
        return -2;
    }

    float nrm = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]) + 1e-6f;
    dir[0] /= nrm;
    dir[1] /= nrm;
    dir[2] /= nrm;

    out->direction.x = dir[0];
    out->direction.y = dir[1];
    out->direction.z = dir[2];
    out->distance_m = clampf(distance_m, DISTANCE_EST_MIN_M, DISTANCE_EST_MAX_M);

    out->position_m.x = ARRAY_CENTER_X + out->distance_m * dir[0];
    out->position_m.y = ARRAY_CENTER_Y + out->distance_m * dir[1];
    out->position_m.z = ARRAY_CENTER_Z + out->distance_m * dir[2];

    out->confidence = 1.0f;
    return 0;
}
