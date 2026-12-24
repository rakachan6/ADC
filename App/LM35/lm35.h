#ifndef APP_LM35_H
#define APP_LM35_H

#include "stm32f4xx_hal.h"

/** @brief Reads an LM35 temperature sensor through a 12-bit ADC. */
class LM35 final
{
public:
    /**
     * @brief Bind the sensor to an ADC.
     * @param adc HAL handle that must outlive this object. Before reading,
     * configure one right-aligned 12-bit channel with software triggering.
     * @param reference_voltage ADC reference voltage (VREF+) in volts.
     */
    constexpr LM35(ADC_HandleTypeDef& adc, float reference_voltage) noexcept
        : adc_(adc), reference_voltage_(reference_voltage) {}

    LM35(const LM35&) = delete;
    LM35& operator=(const LM35&) = delete;

    /**
     * @brief Perform one blocking temperature measurement.
     * @param[out] temperature_c Temperature in degrees Celsius, written on success.
     * @param[in] timeout ADC conversion polling timeout in milliseconds.
     * @return HAL_OK on success or the HAL status of the failed ADC operation.
     * @pre The caller has exclusive use of the initialized ADC.
     */
    HAL_StatusTypeDef read_celsius(float& temperature_c, uint32_t timeout);

private:
    ADC_HandleTypeDef& adc_;
    const float reference_voltage_;
};

#endif
