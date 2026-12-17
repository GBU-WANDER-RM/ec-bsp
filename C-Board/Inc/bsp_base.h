#ifndef BSP_DRIVER_BSP_BASE_H
#define BSP_DRIVER_BSP_BASE_H
#include <stdint.h>
#include "main.h"

/**
 * @note BSP 统一状态码：0 为成功，负数为失败类型
 */
#define BSP_OK          ( 0)
#define BSP_ERROR       (-1)
#define BSP_INIT_FAILED (-2)
#define BSP_BUSY        (-3)
#define BSP_TIMEOUT     (-4)

/**
 * @note 将 HAL 状态码统一转成 BSP 状态码
 * @param status HAL 库函数返回值
 * @return BSP_OK / BSP_BUSY / BSP_TIMEOUT / BSP_ERROR
 */
int32_t BSP_PARAM_CK(HAL_StatusTypeDef status);
#endif //BSP_DRIVER_BSP_BASE_H
