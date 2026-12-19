#include "bsp_adc.h"
#include "bsp_base.h"
#include "bsp_board.h"
#include "stm32f4xx_hal_adc.h"

/**
 * @note 利用 ADC_NUMBER 例化句柄表，顺序与 bsp_adc.h 的枚举一致
 */
static const struct
{
    ADC_HandleTypeDef *hadcx;
}Adc[BSP_ADC_NUMBER] =
{
    {BSP_ADC_0_HANDLE}
};

/**
 * @note weak 回调：规则组转换完成，业务层写同名强符号覆盖
 */
__weak void BSP_ADC_ConvCallback(BSP_ADC_t adc){(void)adc;}

/**
 * @note 用 HAL 句柄反查 ADC 编号
 * @param adc HAL ADC 句柄
 * @return ADC 编号，找不到返回 BSP_ADC_NUMBER
 */
static BSP_ADC_t BSP_ADC_Find(ADC_HandleTypeDef *adc)
{
    for (BSP_ADC_t i = 0; i < BSP_ADC_NUMBER; i++) {
        if (Adc[i].hadcx == adc) return i;
    }
    return BSP_ADC_NUMBER;
}

/*---------------------------开关区---------------------------*/
/**
 * @note 启动 ADC 规则组转换
 * @param adc ADC 编号
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
int32_t BSP_ADC_Start(BSP_ADC_t adc)
{
    if (adc >= BSP_ADC_NUMBER || Adc[adc].hadcx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_ADC_Start(Adc[adc].hadcx);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 停止 ADC 转换
 * @param adc ADC 编号
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
int32_t BSP_ADC_Stop(BSP_ADC_t adc)
{
    if (adc >= BSP_ADC_NUMBER || Adc[adc].hadcx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_ADC_Stop(Adc[adc].hadcx);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 以中断方式启动 ADC 规则组转换
 * @param adc ADC 编号
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
int32_t BSP_ADC_Start_IT(BSP_ADC_t adc)
{
    if (adc >= BSP_ADC_NUMBER || Adc[adc].hadcx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_ADC_Start_IT(Adc[adc].hadcx);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 停止 ADC 中断方式转换
 * @param adc ADC 编号
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
int32_t BSP_ADC_Stop_IT(BSP_ADC_t adc)
{
    if (adc >= BSP_ADC_NUMBER || Adc[adc].hadcx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_ADC_Stop_IT(Adc[adc].hadcx);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 以 DMA 方式启动 ADC 规则组转换
 * @param adc ADC 编号
 * @param data DMA 接收缓冲
 * @param length 转换长度
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
int32_t BSP_ADC_Start_DMA(BSP_ADC_t adc, uint32_t * data, uint32_t length)
{
    if (adc >= BSP_ADC_NUMBER || Adc[adc].hadcx == NULL ||
        data == NULL || length == 0U) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_ADC_Start_DMA(Adc[adc].hadcx, data, length);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 停止 ADC DMA 方式转换
 * @param adc ADC 编号
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
int32_t BSP_ADC_Stop_DMA(BSP_ADC_t adc)
{
    if (adc >= BSP_ADC_NUMBER || Adc[adc].hadcx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_ADC_Stop_DMA(Adc[adc].hadcx);
    return BSP_PARAM_CK(buf);
}

/*---------------------------函数区---------------------------*/
/**
 * @note 获取 ADC HAL 状态
 * @param adc ADC 编号
 * @return ADC 状态；编号或句柄非法返回 0U
 */
uint32_t BSP_ADC_GetState(BSP_ADC_t adc)
{
    if (adc >= BSP_ADC_NUMBER || Adc[adc].hadcx == NULL) return 0U;
    return HAL_ADC_GetState(Adc[adc].hadcx);
}

/**
 * @note 获取 ADC 规则组转换结果
 * @param adc ADC 编号
 * @return 转换值；编号或句柄非法返回 0U
 */
uint32_t BSP_ADC_GetValue(BSP_ADC_t adc)
{
    if (adc >= BSP_ADC_NUMBER || Adc[adc].hadcx == NULL) return 0U;
    return HAL_ADC_GetValue(Adc[adc].hadcx);
}

/**
 * @note 轮询等待 ADC 规则组转换完成
 * @param adc ADC 编号
 * @param timeout 超时时间（ms）
 * @return BSP_OK / BSP_TIMEOUT / BSP_ERROR
 */
int32_t BSP_ADC_PollForConversion(BSP_ADC_t adc, uint32_t timeout)
{
    if (adc >= BSP_ADC_NUMBER || Adc[adc].hadcx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_ADC_PollForConversion(Adc[adc].hadcx, timeout);
    return BSP_PARAM_CK(buf);
}

/*---------------------------回调区---------------------------*/
/**
 * @note 覆盖 HAL weak：规则组转换完成，转交 BSP 回调
 */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    BSP_ADC_t adc = BSP_ADC_Find(hadc);
    if (adc < BSP_ADC_NUMBER)
    {
        BSP_ADC_ConvCallback(adc);
    }
}
