#ifndef BSP_DRIVER_BSP_TIM_H
#define BSP_DRIVER_BSP_TIM_H
#include <stdint.h>

/**
 * @note 定时器编号，BSP_TIM_NUMBER 为数量上限/越界哨兵
 */
typedef enum
{
    BSP_TIM_0 = 0U,
    BSP_TIM_1,
    BSP_TIM_2,
    BSP_TIM_3,
    BSP_TIM_4,
    BSP_TIM_NUMBER
}BSP_TIM_t;

/**
 * @note 定时器通道编号，BSP_TIM_CH_NUMBER 为数量上限/越界哨兵
 */
typedef enum
{
    BSP_TIM_CH1 = 0U,
    BSP_TIM_CH2,
    BSP_TIM_CH3,
    BSP_TIM_CH4,
    BSP_TIM_CH_NUMBER
} BSP_TIM_CH_t;

/**
 * @note 启动/停止定时器基础计数（阻塞）
 */
int32_t BSP_TIM_Start(BSP_TIM_t tim);
int32_t BSP_TIM_Stop(BSP_TIM_t tim);

/**
 * @note 启动/停止定时器基础计数，更新中断触发 BSP_TIM_CallBack_PeriodElapsed
 */
int32_t BSP_TIM_Start_IT(BSP_TIM_t tim);
int32_t BSP_TIM_Stop_IT(BSP_TIM_t tim);

/**
 * @note 启动/停止指定通道 PWM 输出
 * @param tim 定时器编号
 * @param channel 通道编号（需在 board.h 的 ENCH 掩码中使能）
 */
int32_t BSP_TIM_Start_PWM(BSP_TIM_t tim, BSP_TIM_CH_t channel);
int32_t BSP_TIM_Stop_PWM(BSP_TIM_t tim, BSP_TIM_CH_t channel);

/**
 * @note 读取计数器值
 * @param tim 定时器编号
 * @param counter 输出：当前计数值
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_TIM_Get_Counter(BSP_TIM_t tim, int32_t *counter);

/**
 * @note 设置计数器值
 * @param tim 定时器编号
 * @param counter 要写入的计数值
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_TIM_Set_Counter(BSP_TIM_t tim, int32_t counter);

/**
 * @note 在别处可以重写（weak）：定时器更新（周期）中断回调
 * @param tim 定时器编号
 */
void BSP_TIM_CallBack_PeriodElapsed(BSP_TIM_t tim);

#endif //BSP_DRIVER_BSP_TIM_H
