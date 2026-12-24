# Firmware overview

The STM32F411CEUx firmware samples an LM35 temperature sensor on PA0
(ADC1 channel 0) once per second and reports the result in degrees Celsius
over USART1 at 115200 baud (8N1).

1. The CubeMX-generated `main()` initializes HAL, the clock and peripherals,
   then calls `App_Init()` from @ref app.h to send the startup message.
2. The main loop calls `App_Loop()` to schedule measurements using the HAL tick.
   @ref LM35::read_celsius polls the 12-bit ADC and converts
   the sample using a 3.3 V reference and the LM35 scale of 10 mV/°C.
3. USART1 sends either the formatted temperature or the ADC error status.
   The @ref UART wrapper also provides interrupt and DMA transfers.

The @ref swo.c module provides character output for the formatting library
when ITM/SWO trace is enabled.
