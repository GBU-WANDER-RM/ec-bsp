#ifndef BSP_DRIVER_BSP_DELAY_H
#define BSP_DRIVER_BSP_DELAY_H
#include <stdint.h>

/**
 * @note 使能 DWT 周期计数器，使用 DWT 延时前必须调用
 */
void BSP_MicrosecondDelay_DWT_Init(void);

/**
 * @note DWT 微秒级延时，精度高、需先初始化
 * @param us 延时的微秒数
 * @return BSP_OK / BSP_INIT_FAILED（DWT 未使能）
 */
int32_t BSP_MicrosecondDelay_DWT(uint32_t us);

/**
 * @note SysTick 微秒级延时，无需初始化、可长时间延时，精度低于 DWT
 * @param us 延时的微秒数
 */
void BSP_MicrosecondDelay_SysTick(uint32_t us);
#endif //BSP_DRIVER_BSP_DELAY_H
