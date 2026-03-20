#ifndef UART_OUTPUT_H
#define UART_OUTPUT_H

#include <stdint.h>
#include "localization.h"

void UARTOutput_Init(void);
void UARTOutput_SendLocalization(const localization_result_t* result);

#endif
