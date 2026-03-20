#include "spi_capture.h"

#include <stddef.h>

void SPICapture_Init(void)
{
    /* Replace with STM32 SPI + DMA initialization for 8 channels. */
}

int32_t SPICapture_ReadFrame(int16_t frame[SENSOR_COUNT][FRAME_SIZE])
{
    if (frame == NULL)
    {
        return -1;
    }

    /* Placeholder synthetic data path for bring-up tests. */
    for (uint32_t ch = 0U; ch < SENSOR_COUNT; ++ch)
    {
        for (uint32_t i = 0U; i < FRAME_SIZE; ++i)
        {
            frame[ch][i] = (int16_t)((int32_t)((i + ch * 3U) % 128U) - 64);
        }
    }

    return 0;
}
