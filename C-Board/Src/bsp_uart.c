#include "bsp_uart.h"
#include <stdint.h>
#include "bsp_base.h"
#include "bsp_board.h"
#include "stm32f4xx_hal_uart.h"

/**
 * @note 利用 UART_NUMBER 例化句柄表，顺序与 bsp_uart.h 的枚举一致
 */
static const struct
{
    UART_HandleTypeDef *huartx;
} Uart[BSP_UART_NUMBER] =
{
    {BSP_UART_0_HANDLE},
    {BSP_UART_1_HANDLE},
    {BSP_UART_2_HANDLE},
};

/**
 * @note 三个 weak 回调，业务层写同名强符号覆盖
 */
__weak void BSP_UART_TX_CallBack(BSP_UART_t uart){ (void)uart; };
__weak void BSP_UART_RX_CallBack(BSP_UART_t uart){ (void)uart; };
__weak void BSP_UART_RX_CallBackEv(BSP_UART_t uart, uint16_t size){ (void)uart; (void)size;};

/**
 * @note 用 HAL 句柄反查 BSP 串口编号
 * @param huart HAL 串口句柄
 * @return BSP 串口编号，找不到返回 BSP_UART_NUMBER
 */
static BSP_UART_t BSP_UART_Find(UART_HandleTypeDef *huart)
{
    for (BSP_UART_t i = 0; i < BSP_UART_NUMBER; i++) {
        if (Uart[i].huartx == huart) return i;
    }
    return BSP_UART_NUMBER;
}

/**
 * @note 阻塞发送
 * @param uart 串口编号
 * @param data 发送数据
 * @param size 字节数
 * @param timeout 超时时间（ms）
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_UART_TX_POLL(BSP_UART_t uart, const uint8_t *data, uint16_t size, uint32_t timeout)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UART_Transmit(Uart[uart].huartx, data, size, timeout);
    return BSP_PARAM_CK(buf);
};

/**
 * @note 阻塞接收
 * @param uart 串口编号
 * @param data 接收缓冲
 * @param size 字节数
 * @param timeout 超时时间（ms）
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_UART_RX_POLL(BSP_UART_t uart, uint8_t *data, uint16_t size, uint32_t timeout)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UART_Receive(Uart[uart].huartx, data, size, timeout);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 中断发送，完成时回调 BSP_UART_TX_CallBack
 */
int32_t BSP_UART_TX_IT(BSP_UART_t uart, const uint8_t *data, uint16_t size)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UART_Transmit_IT(Uart[uart].huartx, data, size);
    return BSP_PARAM_CK(buf);
}

/**
 * @note 中断接收，收满时回调 BSP_UART_RX_CallBack
 */
int32_t BSP_UART_RX_IT(BSP_UART_t uart, uint8_t *data, uint16_t size)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UART_Receive_IT(Uart[uart].huartx, data, size);
    return BSP_PARAM_CK(buf);
}

/**
 * @note DMA 发送，完成时回调 BSP_UART_TX_CallBack
 */
int32_t BSP_UART_TX_DMA(BSP_UART_t uart, const uint8_t *data, uint16_t size)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UART_Transmit_DMA(Uart[uart].huartx, data, size);
    return BSP_PARAM_CK(buf);
}

/**
 * @note DMA 接收，收满时回调 BSP_UART_RX_CallBack
 */
int32_t BSP_UART_RX_DMA(BSP_UART_t uart, uint8_t *data, uint16_t size)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UART_Receive_DMA(Uart[uart].huartx, data, size);
    return BSP_PARAM_CK(buf);
}

/**
 * @note DMA 空闲中断接收（ReceiveToIdle），空闲或收满时回调 BSP_UART_RX_CallBackEv
 */
int32_t BSP_UART_RX_DMAEx(BSP_UART_t uart, uint8_t *data, uint16_t size)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UARTEx_ReceiveToIdle_DMA(Uart[uart].huartx, data, size);
    if (Uart[uart].huartx->hdmarx != NULL) {          /* 再查空，最后关 */
        __HAL_DMA_DISABLE_IT(Uart[uart].huartx->hdmarx, DMA_IT_HT);
    }
    return BSP_PARAM_CK(buf);
}

/*-------------------------------回调区-----------------------------------*/

/**
 * @note 覆盖 HAL weak：串口发送完成，转交 BSP 回调
 */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    BSP_UART_t uart = BSP_UART_Find(huart);
    if (uart < BSP_UART_NUMBER) {
        BSP_UART_TX_CallBack(uart);
    }
}

/**
 * @note 覆盖 HAL weak：串口接收完成，转交 BSP 回调
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    BSP_UART_t uart = BSP_UART_Find(huart);
    if (uart < BSP_UART_NUMBER)
    {
        BSP_UART_RX_CallBack(uart);
    }
}

/**
 * @note 覆盖 HAL weak：DMA 空闲接收事件，转交 BSP 回调
 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    BSP_UART_t uart = BSP_UART_Find(huart);
    if (uart < BSP_UART_NUMBER)
    {
        BSP_UART_RX_CallBackEv(uart, Size);
    }
}
