#include "bsp_uart.h"
#include <stdint.h>
#include "bsp_base.h"
#include "bsp_board.h"
#include "stm32f4xx_hal_uart.h"

static const struct
{
    UART_HandleTypeDef *huartx;
} Uart[BSP_UART_NUMBER] =
{
    {BSP_UART_0_HANDLE},
    {BSP_UART_1_HANDLE},
    {BSP_UART_2_HANDLE},
};

__weak void BSP_UART_TX_CallBack(BSP_UART_t uart){ (void)uart; };
__weak void BSP_UART_RX_CallBack(BSP_UART_t uart){ (void)uart; };
__weak void BSP_UART_RX_CallBackEv(BSP_UART_t uart, uint16_t size){ (void)uart; (void)size;};


static int32_t BSP_UART_PARAM_CK(HAL_StatusTypeDef status)
{
    switch(status)
    {
    case HAL_OK: return BSP_OK;
    case HAL_BUSY: return BSP_BUSY;
    case HAL_TIMEOUT: return BSP_TIMEOUT;
    default: return BSP_ERROR;
    }
}

static BSP_UART_t BSP_UART_Find(UART_HandleTypeDef *huart)
{
    for (BSP_UART_t i = 0; i < BSP_UART_NUMBER; i++) {
        if (Uart[i].huartx == huart) return i;
    }
    return BSP_UART_NUMBER;
}

int32_t BSP_UART_TX_POLL(BSP_UART_t uart, const uint8_t *data, uint16_t size, uint32_t timeout)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UART_Transmit(Uart[uart].huartx, data, size, timeout);
    return BSP_UART_PARAM_CK(buf);
};

int32_t BSP_UART_RX_POLL(BSP_UART_t uart, uint8_t *data, uint16_t size, uint32_t timeout)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UART_Receive(Uart[uart].huartx, data, size, timeout);
    return BSP_UART_PARAM_CK(buf);
}

int32_t BSP_UART_TX_IT(BSP_UART_t uart, const uint8_t *data, uint16_t size)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UART_Transmit_IT(Uart[uart].huartx, data, size);
    return BSP_UART_PARAM_CK(buf);
}

int32_t BSP_UART_RX_IT(BSP_UART_t uart, uint8_t *data, uint16_t size)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UART_Receive_IT(Uart[uart].huartx, data, size);
    return BSP_UART_PARAM_CK(buf);
}

int32_t BSP_UART_TX_DMA(BSP_UART_t uart, const uint8_t *data, uint16_t size)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UART_Transmit_DMA(Uart[uart].huartx, data, size);
    return BSP_UART_PARAM_CK(buf);
}

int32_t BSP_UART_RX_DMA(BSP_UART_t uart, uint8_t *data, uint16_t size)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UART_Receive_DMA(Uart[uart].huartx, data, size);
    return BSP_UART_PARAM_CK(buf);
}

int32_t BSP_UART_RX_DMAEx(BSP_UART_t uart, uint8_t *data, uint16_t size)
{
    if (uart >= BSP_UART_NUMBER || Uart[uart].huartx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_UARTEx_ReceiveToIdle_DMA(Uart[uart].huartx, data, size);
    if (Uart[uart].huartx->hdmarx != NULL) {          /* 再查空，最后关 */
        __HAL_DMA_DISABLE_IT(Uart[uart].huartx->hdmarx, DMA_IT_HT);
    }
    return BSP_UART_PARAM_CK(buf);
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    BSP_UART_t uart = BSP_UART_Find(huart);
    if (uart < BSP_UART_NUMBER) {
        BSP_UART_TX_CallBack(uart);
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    BSP_UART_t uart = BSP_UART_Find(huart);
    if (uart < BSP_UART_NUMBER)
    {
        BSP_UART_RX_CallBack(uart);
    }
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    BSP_UART_t uart = BSP_UART_Find(huart);
    if (uart < BSP_UART_NUMBER)
    {
        BSP_UART_RX_CallBackEv(uart, Size);
    }
}

