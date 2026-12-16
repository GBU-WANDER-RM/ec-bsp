#ifndef BSP_DRIVER_BSP_BASE_H
#define BSP_DRIVER_BSP_BASE_H
#include <stdint.h>
#include "main.h"

#define BSP_OK          ( 0)
#define BSP_ERROR       (-1)
#define BSP_INIT_FAILED (-2)
#define BSP_BUSY        (-3)
#define BSP_TIMEOUT     (-4)

int32_t BSP_PARAM_CK(HAL_StatusTypeDef status);
#endif //BSP_DRIVER_BSP_BASE_H