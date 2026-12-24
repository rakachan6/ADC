#include "lm35.h"

namespace
{
constexpr float adc_max_code = 4095.0f;
constexpr float lm35_volts_per_degree = 0.010f;
}

HAL_StatusTypeDef LM35::read_celsius(float& temperature_c, uint32_t timeout)
{
    const HAL_StatusTypeDef start_status = HAL_ADC_Start(&adc_);
    if (start_status != HAL_OK)
    {
        return start_status;
    }

    const HAL_StatusTypeDef poll_status = HAL_ADC_PollForConversion(&adc_, timeout);
    uint32_t sample = 0;
    if (poll_status == HAL_OK)
    {
        sample = HAL_ADC_GetValue(&adc_);
    }

    const HAL_StatusTypeDef stop_status = HAL_ADC_Stop(&adc_);
    if (poll_status != HAL_OK)
    {
        return poll_status;
    }
    if (stop_status != HAL_OK)
    {
        return stop_status;
    }

    const float output_voltage = sample * reference_voltage_ / adc_max_code;
    temperature_c = output_voltage / lm35_volts_per_degree;
    return HAL_OK;
}
