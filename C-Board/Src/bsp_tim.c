#include "bsp_tim.h"
#include "bsp_base.h"
#include "bsp_board.h"
#include "main.h"

/**
 * @note 利用 TIM_NUMBER 例化句柄表，en_ch 为 board.h 配置的可用通道掩码
 */
static const struct
{
    TIM_HandleTypeDef *htimx;
    uint32_t en_ch;
} Tim[BSP_TIM_NUMBER] =
{
    {BSP_TIM_0_HANDLE, BSP_TIM_0_ENCH},
    {BSP_TIM_1_HANDLE, BSP_TIM_1_ENCH},
    {BSP_TIM_2_HANDLE, BSP_TIM_2_ENCH},
    {BSP_TIM_3_HANDLE, BSP_TIM_3_ENCH},
    {BSP_TIM_4_HANDLE, BSP_TIM_4_ENCH},
};

/**
 * @note BSP 通道编号 -> HAL 的 TIM_CHANNEL_x 宏（F4 下不是连续整数，必须查表）
 */
static const uint32_t HAL_CH[BSP_TIM_CH_NUMBER] =
{
    TIM_CHANNEL_1, TIM_CHANNEL_2, TIM_CHANNEL_3, TIM_CHANNEL_4
};

/**
 * @note 在别处可以重写（weak）：定时器更新中断回调
 * @param tim 定时器编号
 */
__weak void BSP_TIM_CallBack_PeriodElapsed(BSP_TIM_t tim) { (void)tim; }

/**
 * @note 校验定时器与通道是否合法且已使能（查 ENCH 掩码）
 * @param tim 定时器编号
 * @param channel 通道编号
 * @return BSP_OK / BSP_ERROR
 */
static int32_t BSP_TIM_CH_CK(BSP_TIM_t tim, BSP_TIM_CH_t channel)
{
    if (tim >= BSP_TIM_NUMBER)                    return BSP_ERROR;
    if (channel >= BSP_TIM_CH_NUMBER)             return BSP_ERROR;
    if ((Tim[tim].en_ch & (1U << channel)) == 0U) return BSP_ERROR;
    return BSP_OK;
}

/**
 * @note 用 HAL 句柄反查定时器编号
 * @param htim HAL 定时器句柄
 * @return 定时器编号，找不到返回 BSP_TIM_NUMBER
 */
static BSP_TIM_t BSP_TIM_Find(TIM_HandleTypeDef *htim)
{
    for (BSP_TIM_t i = 0; i < BSP_TIM_NUMBER; i++) {
        if (Tim[i].htimx == htim) return i;
    }
    return BSP_TIM_NUMBER;
}

/*-------------------------------开关区-----------------------------------*/
/**
 * @note 启动定时器基础计数
 */
int32_t BSP_TIM_Start(BSP_TIM_t tim)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_Base_Start(Tim[tim].htimx);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 停止定时器基础计数
 */
int32_t BSP_TIM_Stop(BSP_TIM_t tim)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_Base_Stop(Tim[tim].htimx);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 启动基础计数并使能更新中断
 */
int32_t BSP_TIM_Start_IT(BSP_TIM_t tim)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_Base_Start_IT(Tim[tim].htimx);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 停止基础计数并关闭更新中断
 */
int32_t BSP_TIM_Stop_IT(BSP_TIM_t tim)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_Base_Stop_IT(Tim[tim].htimx);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 启动指定通道 PWM 输出
 */
int32_t BSP_TIM_Start_PWM(BSP_TIM_t tim, BSP_TIM_CH_t channel)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    if (BSP_TIM_CH_CK(tim, channel) != BSP_OK) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_PWM_Start(Tim[tim].htimx, HAL_CH[channel]);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 停止指定通道 PWM 输出
 */
int32_t BSP_TIM_Stop_PWM(BSP_TIM_t tim, BSP_TIM_CH_t channel)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    if (BSP_TIM_CH_CK(tim, channel) != BSP_OK) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_PWM_Stop(Tim[tim].htimx, HAL_CH[channel]);
    return BSP_PARAM_CK(buf);
}

/*-------------------------------数据区-----------------------------------*/
/**
 * @note 读取计数器当前值
 * @param counter 输出：计数器值
 */
int32_t BSP_TIM_Get_Counter(BSP_TIM_t tim, int32_t *counter)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL || counter == NULL) return BSP_ERROR;
    *counter = __HAL_TIM_GET_COUNTER(Tim[tim].htimx);
    return BSP_OK;
}

/**
 * @note 写入计数器值
 */
int32_t BSP_TIM_Set_Counter(BSP_TIM_t tim, int32_t counter)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    __HAL_TIM_SET_COUNTER(Tim[tim].htimx, counter);
    return BSP_OK;
}

/*-------------------------------回调区-----------------------------------*/

/**
 * @note 覆盖 HAL weak：定时器更新中断，转交 BSP 回调
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    BSP_TIM_t tim = BSP_TIM_Find(htim);
    if (tim < BSP_TIM_NUMBER)
    {
        BSP_TIM_CallBack_PeriodElapsed(tim);
    }
}
