#ifndef BSP_DRIVER_BSP_WDG_H
#define BSP_DRIVER_BSP_WDG_H
#include <stdint.h>

/**
 * @note 独立看门狗编号，BSP_IWDG_NUMBER 为数量上限/越界哨兵
 */
typedef enum
{
    BSP_IWDG = 0U,
    BSP_IWDG_NUMBER,
}BSP_IWDG_t;

/**
 * @note 窗口看门狗编号，BSP_WWDG_NUMBER 为数量上限/越界哨兵
 */
typedef enum
{
    BSP_WWDG = 0U,
    BSP_WWDG_NUMBER,
}BSP_WWDG_t;

/**
 * @note 喂独立看门狗；IWDG 初始化由 CubeMX 生成的 MX_IWDG_Init() 完成
 * @param iwdg 看门狗编号
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_IWDG_Refresh(BSP_IWDG_t iwdg);

/**
 * @note 喂窗口看门狗（必须在窗口内喂）；WWDG 初始化由 MX_WWDG_Init() 完成
 * @param wwdg 看门狗编号
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_WWDG_Refresh(BSP_WWDG_t wwdg);

#endif //BSP_DRIVER_BSP_WDG_H
