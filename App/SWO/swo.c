#include "stm32f4xx.h"
#include "printf.h"

void _putchar(char character)
{
    if ((CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk) != 0U)
    {
        ITM_SendChar((uint8_t)character);
    }
}
