#ifndef SPI_CAPTURE_H
#define SPI_CAPTURE_H

#include <stdint.h>
#include "app_config.h"

void SPICapture_Init(void);
int32_t SPICapture_ReadFrame(int16_t frame[SENSOR_COUNT][FRAME_SIZE]);

#endif
