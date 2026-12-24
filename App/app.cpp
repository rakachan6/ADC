#include "app.h"
#include "uart.h"

void App_Init(void)
{
    // Called after CubeMX initializes all peripherals.
}

void App_Loop(void)
{
    // Application code can use uart1 here.
}

// HAL callbacks run in interrupt context. Keep the handlers short.
void HAL_UART_TxCpltCallback(UART_HandleTypeDef* huart)
{
    if (huart->Instance == USART1)
    {
        // Transmission completed.
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef* huart)
{
    if (huart->Instance == USART1)
    {
        // RX buffer filled. Circular DMA continues receiving.
    }
}

void HAL_UART_RxHalfCpltCallback(UART_HandleTypeDef* huart)
{
    if (huart->Instance == USART1)
    {
        // First half of the DMA RX buffer filled.
    }
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef* huart)
{
    if (huart->Instance == USART1)
    {
        // Handle UART errors here.
    }
}
