#ifndef APP_UART_H
#define APP_UART_H

#include "stm32f4xx_hal.h"

class UART final
{
public:
    // The HAL handle is owned and initialized by CubeMX.
    explicit constexpr UART(UART_HandleTypeDef& handle) noexcept
        : handle_(handle) {}

    UART(const UART&) = delete;
    UART& operator=(const UART&) = delete;

    // Blocking transfers. Timeout is in milliseconds.
    HAL_StatusTypeDef transmit_poll(const uint8_t* data, uint16_t size, uint32_t timeout);
    HAL_StatusTypeDef receive_poll(uint8_t* data, uint16_t size, uint32_t timeout);

    // Non-blocking transfers. HAL_OK means the transfer has started.
    // Keep buffers valid until completion or successful abort.
    HAL_StatusTypeDef transmit_it(const uint8_t* data, uint16_t size);
    HAL_StatusTypeDef receive_it(uint8_t* data, uint16_t size);

    // TX DMA is normal; RX DMA is circular in the current USART1 configuration.
    // Process each completed RX half before DMA overwrites it.
    HAL_StatusTypeDef transmit_dma(const uint8_t* data, uint16_t size);
    HAL_StatusTypeDef receive_dma(uint8_t* data, uint16_t size);

    // Blocking abort of RX only (IT or DMA). Call from main/thread context.
    HAL_StatusTypeDef stop_receive();

private:
    UART_HandleTypeDef& handle_;
};

extern UART uart1;

#endif
