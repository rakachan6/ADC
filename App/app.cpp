#include "app.h"
#include "lm35.h"
#include "printf.h"
#include "uart.h"

extern "C" ADC_HandleTypeDef hadc1;

namespace
{
constexpr float adc_reference_voltage = 3.19f;
constexpr uint32_t temperature_interval_ms = 1000;
constexpr uint32_t adc_timeout_ms = 10;
constexpr uint32_t uart_timeout_ms = 10;

LM35 lm35{hadc1, adc_reference_voltage};
uint32_t last_temperature_read_ms;
}

void App_Init(void)
{
    constexpr uint8_t ready_message[] = "ADC ready\r\n";
    uart1.transmit_poll(ready_message, sizeof(ready_message) - 1, uart_timeout_ms);
    last_temperature_read_ms = HAL_GetTick();
}

void App_Loop(void)
{
    const uint32_t now = HAL_GetTick();
    if (now - last_temperature_read_ms < temperature_interval_ms)
    {
        return;
    }
    last_temperature_read_ms = now;

    float temperature_c;
    const HAL_StatusTypeDef status = lm35.read_celsius(temperature_c, adc_timeout_ms);
    char message[48];
    int length;
    if (status == HAL_OK)
    {
        length = snprintf_(message, sizeof(message), "LM35: %.1f C\r\n",
                           static_cast<double>(temperature_c));
    }
    else
    {
        length = snprintf_(message, sizeof(message), "LM35: ADC read failed (%d)\r\n",
                           static_cast<int>(status));
    }

    if (length > 0 && static_cast<size_t>(length) < sizeof(message))
    {
        uart1.transmit_poll(reinterpret_cast<const uint8_t*>(message),
                            static_cast<uint16_t>(length), uart_timeout_ms);
    }
}
