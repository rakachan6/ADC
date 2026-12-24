#ifndef APP_LM35_H
#define APP_LM35_H

#include "stm32f4xx_hal.h"

class LM35 final
{
public:
    // The ADC must be initialized for one right-aligned, 12-bit channel
    // with software triggering. reference_voltage is ADC VREF+ in volts.
    constexpr LM35(ADC_HandleTypeDef& adc, float reference_voltage) noexcept
        : adc_(adc), reference_voltage_(reference_voltage) {}

    LM35(const LM35&) = delete;
    LM35& operator=(const LM35&) = delete;

    // Blocking read from the main loop. Requires exclusive use of the ADC.
    // Updates temperature_c only on success. Timeout is in milliseconds.
    HAL_StatusTypeDef read_celsius(float& temperature_c, uint32_t timeout);

private:
    ADC_HandleTypeDef& adc_;
    const float reference_voltage_;
};

#endif
