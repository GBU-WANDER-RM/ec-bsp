#include "bsp_wdg.h"

#include "bsp_base.h"
#include "bsp_board.h"
#include "stm32f4xx_hal_iwdg.h"
#include "stm32f4xx_hal_wwdg.h"

/**
 * @note 利用 IWDG_NUMBER 例化句柄表，顺序与 bsp_wdg.h 的枚举一致
 */
static const struct
{
    IWDG_HandleTypeDef * hiwdgx;
} Iwdg[BSP_IWDG_NUMBER] =
{
    {BSP_IWDG_HANDLE}
};

/**
 * @note 利用 WWDG_NUMBER 例化句柄表，顺序与 bsp_wdg.h 的枚举一致
 */
static const struct
{
    WWDG_HandleTypeDef * hwwdgx;
} Wwdg[BSP_WWDG_NUMBER] =
{
    {BSP_WWDG_HANDLE}
};

/**
 * @note 喂独立看门狗
 * @param iwdg 看门狗编号
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_IWDG_Refresh(BSP_IWDG_t iwdg)
{
    if (iwdg >= BSP_IWDG_NUMBER || Iwdg[iwdg].hiwdgx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_IWDG_Refresh(Iwdg[iwdg].hiwdgx);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 喂窗口看门狗（必须在窗口内喂）
 * @param wwdg 看门狗编号
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_WWDG_Refresh(BSP_WWDG_t wwdg)
{
    if (wwdg >= BSP_WWDG_NUMBER || Wwdg[wwdg].hwwdgx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_WWDG_Refresh(Wwdg[wwdg].hwwdgx);
    return BSP_PARAM_CK(buf);
}
