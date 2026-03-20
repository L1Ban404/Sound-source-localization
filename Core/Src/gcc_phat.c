#include "gcc_phat.h"

#include <math.h>
#include <stddef.h>

static float normalize_corr(float num, float e1, float e2)
{
    float denom = sqrtf(e1 * e2) + 1e-6f;
    return num / denom;
}

static int32_t estimate_lag(
    const int16_t* ref,
    const int16_t* sig,
    uint32_t length,
    int32_t max_lag,
    float* peak_score)
{
    float ref_energy = 0.0f;
    float sig_energy = 0.0f;
    for (uint32_t i = 0U; i < length; ++i)
    {
        float r = (float)ref[i];
        float s = (float)sig[i];
        ref_energy += r * r;
        sig_energy += s * s;
    }

    float best = -1e9f;
    int32_t best_lag = 0;

    for (int32_t lag = -max_lag; lag <= max_lag; ++lag)
    {
        float corr = 0.0f;
        for (uint32_t i = 0U; i < length; ++i)
        {
            int32_t j = (int32_t)i + lag;
            if ((j < 0) || (j >= (int32_t)length))
            {
                continue;
            }
            corr += (float)ref[i] * (float)sig[j];
        }

        float score = normalize_corr(corr, ref_energy, sig_energy);
        if (score > best)
        {
            best = score;
            best_lag = lag;
        }
    }

    *peak_score = best;
    return best_lag;
}

int32_t GCCPHAT_Estimate(
    int16_t frame[SENSOR_COUNT][FRAME_SIZE],
    float sample_rate_hz,
    uint32_t max_lag,
    tdoa_result_t* out)
{
    if ((frame == NULL) || (out == NULL) || (sample_rate_hz <= 0.0f))
    {
        return -1;
    }

    if (max_lag > FRAME_SIZE - 1U)
    {
        max_lag = FRAME_SIZE - 1U;
    }

    float conf_acc = 0.0f;
    for (uint32_t ch = 1U; ch < SENSOR_COUNT; ++ch)
    {
        float peak = 0.0f;
        int32_t lag = estimate_lag(frame[0], frame[ch], FRAME_SIZE, (int32_t)max_lag, &peak);
        out->lag_samples[ch - 1U] = lag;
        out->tdoa_s[ch - 1U] = (float)lag / sample_rate_hz;
        conf_acc += fmaxf(0.0f, peak);
    }

    out->confidence = conf_acc / (float)(SENSOR_COUNT - 1U);
    return 0;
}
