#ifndef APP_H
#define APP_H

/** @file
 * @brief Application hooks called by the firmware entry point.
 */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Send the startup message and start the measurement schedule.
 * @pre HAL, ADC1 and USART1 are initialized.
 */
void App_Init(void);

/**
 * @brief Read the sensor and report the result when the sampling interval elapses.
 * @pre App_Init() has run.
 */
void App_Loop(void);

#ifdef __cplusplus
}
#endif

#endif
