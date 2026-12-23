#ifndef BSP_DRIVER_BSP_ADC_H
#define BSP_DRIVER_BSP_ADC_H
#include <stdint.h>

/**
 * @note ADC 编号，BSP_ADC_NUMBER 为数量上限/越界哨兵
 */
typedef enum
{
    BSP_ADC_0 = 0U,
    BSP_ADC_NUMBER
}BSP_ADC_t;

/**
 * @note 启动 ADC 规则组转换（阻塞式）
 * @param adc ADC 编号
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
int32_t BSP_ADC_Start(BSP_ADC_t adc);

/**
 * @note 停止 ADC 转换
 * @param adc ADC 编号
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
int32_t BSP_ADC_Stop(BSP_ADC_t adc);

/**
 * @note 以中断方式启动 ADC 规则组转换
 * @param adc ADC 编号
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
int32_t BSP_ADC_Start_IT(BSP_ADC_t adc);

/**
 * @note 停止 ADC 中断方式转换
 * @param adc ADC 编号
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
int32_t BSP_ADC_Stop_IT(BSP_ADC_t adc);

/**
 * @note 以 DMA 方式启动 ADC 规则组转换
 * @param adc ADC 编号
 * @param data DMA 接收缓冲
 * @param length 转换长度
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
int32_t BSP_ADC_Start_DMA(BSP_ADC_t adc, uint32_t * data, uint32_t length);

/**
 * @note 停止 ADC DMA 方式转换
 * @param adc ADC 编号
 * @return BSP_OK / BSP_BUSY / BSP_ERROR
 */
int32_t BSP_ADC_Stop_DMA(BSP_ADC_t adc);

/**
 * @note 获取 ADC HAL 状态
 * @param adc ADC 编号
 * @return ADC 状态；编号或句柄非法返回 0U
 */
uint32_t BSP_ADC_GetState(BSP_ADC_t adc);

/**
 * @note 获取 ADC 规则组转换结果
 * @param adc ADC 编号
 * @return 转换值；编号或句柄非法返回 0U
 */
uint32_t BSP_ADC_GetValue(BSP_ADC_t adc);

/**
 * @note 轮询等待 ADC 规则组转换完成
 * @param adc ADC 编号
 * @param timeout 超时时间（ms）
 * @return BSP_OK / BSP_TIMEOUT / BSP_ERROR
 */
int32_t BSP_ADC_PollForConversion(BSP_ADC_t adc, uint32_t timeout);

/**
 * @note 在别处可以重写（weak）：规则组转换完成回调
 * @param adc ADC 编号
 */
void BSP_ADC_ConvCallback(BSP_ADC_t adc);
#endif //BSP_DRIVER_BSP_ADC_H
