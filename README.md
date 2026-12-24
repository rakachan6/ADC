# ADC — STM32F411 and LM35 thermometer

This firmware for the STM32F411CEUx reads the LM35 temperature sensor once per second using the 12-bit ADC and sends the temperature in degrees Celsius over USART1. It sends `ADC ready` on startup.

## Wiring

The current configuration requires an STM32F411CEUx board with a 25 MHz external crystal (HSE). The firmware sets the system clock to 100 MHz.

| Signal | Connection |
| --- | --- |
| LM35 `VOUT` | `PA0` (`ADC1_IN0`) |
| LM35 `VS` | 5 V supply. The sensor operates from 4 V to 30 V |
| LM35 and USB-to-UART adapter `GND` | STM32 board ground |
| `PA9` (`USART1_TX`) | `RX` on a USB-to-UART adapter with 3.3 V logic levels |

See the [LM35 datasheet](docs/LM35/lm35_datasheet.pdf) for the sensor package pinout.

## Build

Install CMake 3.22 or later, Ninja, and the Arm GNU Toolchain for `arm-none-eabi`. Make sure `cmake`, `ninja`, `arm-none-eabi-gcc`, and `arm-none-eabi-g++` are available on your `PATH`.

Run these commands from the repository root to build the Debug configuration.

```bash
cmake --preset Debug
cmake --build --preset Debug
```

The build produces `build/Debug/ADC.elf`. For a Release build, use `--preset Release` in both commands. The resulting file is `build/Release/ADC.elf`.

## Flash and run

Connect an ST-Link probe to the board's SWD interface. Run this command from the repository root to flash the Debug build with OpenOCD.

```bash
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg \
  -c "program build/Debug/ADC.elf verify reset exit"
```

Open the USB-to-UART serial port at **115200 baud** with **8N1** and flow control disabled. Reset the board to see the startup message followed by readings like these.

```text
ADC ready
LM35: 24.9 C
LM35: 25.0 C
```

If an ADC read fails, the firmware sends `LM35: ADC read failed (<HAL status code>)`.

## Temperature calculation

For each reading, the application starts the ADC, polls for the result using STM32 HAL, and stops the conversion. It calculates the temperature as `ADC code × VREF+ / (4095 × 0.010 V/°C)`. The reference voltage and sampling interval are set to 3.3 V and 1000 ms in [`App/app.cpp`](App/app.cpp).

## Project structure

| Path | Purpose |
| --- | --- |
| [`App/app.cpp`](App/app.cpp) | Schedules measurements and sends the results |
| [`App/LM35/`](App/LM35/) | Reads the ADC and converts the voltage to temperature |
| [`App/UART/`](App/UART/) | UART wrapper around STM32 HAL |
| [`App/SWO/`](App/SWO/) | Debug character output over ITM/SWO |
| [`Core/`](Core/) and [`Drivers/`](Drivers/) | Microcontroller initialization, STM32 HAL, and CMSIS |
| [`ADC.ioc`](ADC.ioc) | STM32CubeMX peripheral configuration |
| [`libs/printf/`](libs/printf/) | Output formatting library |

## API documentation

With Doxygen installed, run `doxygen Doxyfile` from the repository root and
open `build/doxygen/html/index.html` in a browser.
