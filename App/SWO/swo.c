#include "stm32f4xx.h"
#include "printf.h"

/** @file
 * @brief Character output for the formatting library over ITM/SWO.
 */

/**
 * @brief Send a character through ITM port 0 when trace is enabled.
 * @param character Character from the formatting library.
 */
void _putchar(char character)
{
    if ((CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk) != 0U)
    {
        ITM_SendChar((uint8_t)character);
    }
}
