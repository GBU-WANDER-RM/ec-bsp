#include "bsp_base.h"
#include "stm32f4xx_hal.h"

int32_t BSP_PARAM_CK(HAL_StatusTypeDef status)
{
    switch(status)
    {
        case HAL_OK: return BSP_OK;
        case HAL_BUSY: return BSP_BUSY;
        case HAL_TIMEOUT: return BSP_TIMEOUT;
        default: return BSP_ERROR;
    }
}