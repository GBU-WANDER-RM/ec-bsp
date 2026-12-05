#include "bsp_base.h"
#include "stm32f4xx_hal.h"

void BSP_Delay(uint32_t ms)
{
    HAL_Delay(ms);
}
