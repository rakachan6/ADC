# Firmware overview

The STM32F411CEUx firmware samples an LM35 temperature sensor on PA0
(ADC1 channel 0) once per second and reports the result in degrees Celsius
over USART1 at 115200 baud (8N1).

1. The CubeMX-generated `main()` initializes HAL, the clock and peripherals,
   then calls `App_Init()` from @ref app.h to send the startup message.
2. The main loop calls `App_Loop()` to schedule measurements using the HAL tick.
   @ref LM35::read_celsius polls the 12-bit ADC and converts
   the sample using the configured reference voltage of 3.19 V and the LM35 scale of 10 mV/°C.
3. USART1 sends the formatted LM35 temperature readings and reports ADC errors.
   The @ref UART wrapper also provides interrupt and DMA transfers.

The @ref swo.c module provides debug character output via ITM/SWO when trace
is enabled.
