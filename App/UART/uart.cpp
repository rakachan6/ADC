#include "uart.h"

extern "C" UART_HandleTypeDef huart1;

UART uart1{huart1};

HAL_StatusTypeDef UART::transmit_poll(const uint8_t* data, uint16_t size, uint32_t timeout)
{
    return HAL_UART_Transmit(&handle_, data, size, timeout);
}

HAL_StatusTypeDef UART::receive_poll(uint8_t* data, uint16_t size, uint32_t timeout)
{
    return HAL_UART_Receive(&handle_, data, size, timeout);
}

HAL_StatusTypeDef UART::transmit_it(const uint8_t* data, uint16_t size)
{
    return HAL_UART_Transmit_IT(&handle_, data, size);
}

HAL_StatusTypeDef UART::receive_it(uint8_t* data, uint16_t size)
{
    return HAL_UART_Receive_IT(&handle_, data, size);
}

HAL_StatusTypeDef UART::transmit_dma(const uint8_t* data, uint16_t size)
{
    return HAL_UART_Transmit_DMA(&handle_, data, size);
}

HAL_StatusTypeDef UART::receive_dma(uint8_t* data, uint16_t size)
{
    return HAL_UART_Receive_DMA(&handle_, data, size);
}

HAL_StatusTypeDef UART::stop_receive()
{
    return HAL_UART_AbortReceive(&handle_);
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
