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
