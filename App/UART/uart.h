#ifndef APP_UART_H
#define APP_UART_H

#include "stm32f4xx_hal.h"

/** @file
 * @brief STM32 HAL UART wrapper and the USART1 instance.
 */

/** @brief Provides blocking, interrupt-driven and DMA UART transfers. */
class UART final
{
public:
    /**
     * @brief Bind to a HAL handle managed by CubeMX.
     * @param handle HAL handle that must outlive this object.
     */
    explicit constexpr UART(UART_HandleTypeDef& handle) noexcept
        : handle_(handle) {}

    UART(const UART&) = delete;
    UART& operator=(const UART&) = delete;

    /**
     * @brief Send data in blocking mode.
     * @param[in] data Buffer to transmit.
     * @param[in] size Number of bytes to send with the current USART1 configuration.
     * @param[in] timeout Timeout in milliseconds.
     * @return HAL status of the transfer.
     */
    HAL_StatusTypeDef transmit_poll(const uint8_t* data, uint16_t size, uint32_t timeout);
    /**
     * @brief Receive data in blocking mode.
     * @param[out] data Buffer for received data.
     * @param[in] size Number of bytes to receive with the current USART1 configuration.
     * @param[in] timeout Timeout in milliseconds.
     * @return HAL status of the transfer.
     */
    HAL_StatusTypeDef receive_poll(uint8_t* data, uint16_t size, uint32_t timeout);

    /**
     * @brief Start an interrupt-driven transmission.
     * @param[in] data Buffer to transmit. Keep it valid until completion or successful abort.
     * @param[in] size Number of bytes to send with the current USART1 configuration.
     * @return HAL_OK if the transfer started or the HAL error status.
     */
    HAL_StatusTypeDef transmit_it(const uint8_t* data, uint16_t size);
    /**
     * @brief Start an interrupt-driven reception.
     * @param[out] data Receive buffer. Keep it valid until completion or successful abort.
     * @param[in] size Number of bytes to receive with the current USART1 configuration.
     * @return HAL_OK if the transfer started or the HAL error status.
     */
    HAL_StatusTypeDef receive_it(uint8_t* data, uint16_t size);

    /**
     * @brief Start a DMA transmission. USART1 uses normal DMA mode for TX.
     * @param[in] data Buffer to transmit. Keep it valid until completion or successful abort.
     * @param[in] size Number of bytes to send with the current USART1 configuration.
     * @return HAL_OK if the transfer started or the HAL error status.
     */
    HAL_StatusTypeDef transmit_dma(const uint8_t* data, uint16_t size);
    /**
     * @brief Start a DMA reception. USART1 uses circular DMA mode for RX.
     * @param[out] data Receive buffer. Keep it valid until successful abort and
     * process each filled half before DMA overwrites it.
     * @param[in] size Receive buffer size in bytes with the current USART1 configuration.
     * @return HAL_OK if the transfer started or the HAL error status.
     */
    HAL_StatusTypeDef receive_dma(uint8_t* data, uint16_t size);

    /**
     * @brief Abort an interrupt or DMA reception in blocking mode.
     * @pre Call from main or thread context.
     * @return HAL status of the abort.
     */
    HAL_StatusTypeDef stop_receive();

private:
    UART_HandleTypeDef& handle_;
};

/** @brief Wrapper for the USART1 handle initialized by CubeMX. */
extern UART uart1;

#endif
