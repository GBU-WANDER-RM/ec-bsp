#ifndef BSP_DRIVER_BSP_UART_H
#define BSP_DRIVER_BSP_UART_H
#include <stdint.h>

/**
 * @note 串口编号，BSP_UART_NUMBER 为数量上限/越界哨兵
 */
typedef enum
{
    BSP_UART_0 = 0U,
    BSP_UART_1,
    BSP_UART_2,
    BSP_UART_NUMBER
} BSP_UART_t;

/**
 * @note 阻塞发送
 * @param uart 串口编号
 * @param data 发送数据
 * @param size 字节数
 * @param timeout 超时时间（ms）
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_UART_TX_POLL(BSP_UART_t uart, const uint8_t *data, uint16_t size, uint32_t timeout);

/**
 * @note 阻塞接收
 * @param uart 串口编号
 * @param data 接收缓冲
 * @param size 字节数
 * @param timeout 超时时间（ms）
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_UART_RX_POLL(BSP_UART_t uart, uint8_t *data, uint16_t size, uint32_t timeout);

/**
 * @note 中断发送，完成时回调 BSP_UART_TX_CallBack
 */
int32_t BSP_UART_TX_IT(BSP_UART_t uart, const uint8_t *data, uint16_t size);

/**
 * @note 中断接收，收满时回调 BSP_UART_RX_CallBack
 */
int32_t BSP_UART_RX_IT(BSP_UART_t uart, uint8_t *data, uint16_t size);

/**
 * @note DMA 发送，完成时回调 BSP_UART_TX_CallBack
 */
int32_t BSP_UART_TX_DMA(BSP_UART_t uart, const uint8_t *data, uint16_t size);

/**
 * @note DMA 接收，收满时回调 BSP_UART_RX_CallBack
 */
int32_t BSP_UART_RX_DMA(BSP_UART_t uart, uint8_t *data, uint16_t size);

/**
 * @note DMA 空闲中断接收（ReceiveToIdle），空闲或收满时回调 BSP_UART_RX_CallBackEv
 */
int32_t BSP_UART_RX_DMAEx(BSP_UART_t uart, uint8_t *data, uint16_t size);

/**
 * @note 在别处可以重写（weak）：发送完成回调
 * @param uart 串口编号
 */
void BSP_UART_TX_CallBack(BSP_UART_t uart);

/**
 * @note 在别处可以重写（weak）：接收完成回调
 * @param uart 串口编号
 */
void BSP_UART_RX_CallBack(BSP_UART_t uart);

/**
 * @note 在别处可以重写（weak）：DMA 空闲接收事件回调
 * @param uart 串口编号
 * @param size 本次收到的字节数
 */
void BSP_UART_RX_CallBackEv(BSP_UART_t uart, uint16_t size);

#endif //BSP_DRIVER_BSP_UART_H
