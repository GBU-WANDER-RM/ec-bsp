#include "bsp_base.h"
#include "stm32f4xx_hal.h"

/**
 * @note 将 HAL 状态码统一转成 BSP 状态码
 * @param status HAL 库函数返回值
 * @return BSP_OK / BSP_BUSY / BSP_TIMEOUT / BSP_ERROR
 */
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
