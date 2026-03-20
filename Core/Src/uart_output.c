#include "uart_output.h"

#include <stddef.h>
#include <stdio.h>

void UARTOutput_Init(void)
{
    /* Replace with HAL_UART_Init + DMA/IT Tx setup. */
}

void UARTOutput_SendLocalization(const localization_result_t* result)
{
    if (result == NULL)
    {
        return;
    }

    char msg[160];
    int n = snprintf(msg,
                     sizeof(msg),
                     "SRC3D,x=%.3f,y=%.3f,z=%.3f,dist=%.3f,conf=%.2f\r\n",
                     result->position_m.x,
                     result->position_m.y,
                     result->position_m.z,
                     result->distance_m,
                     result->confidence);

    if (n > 0)
    {
        /* Replace with HAL_UART_Transmit or DMA ring-buffer enqueue. */
        (void)msg;
    }
}
