#ifndef BSP_DRIVER_BSP_UART_H
#define BSP_DRIVER_BSP_UART_H
#include <stdint.h>

typedef enum
{
    BSP_UART_0 = 0U,
    BSP_UART_1,
    BSP_UART_2,
    BSP_UART_NUMBER
} BSP_UART_t;

int32_t BSP_UART_TX_POLL(BSP_UART_t uart, const uint8_t *data, uint16_t size, uint32_t timeout);
int32_t BSP_UART_RX_POLL(BSP_UART_t uart, uint8_t *data, uint16_t size, uint32_t timeout);
int32_t BSP_UART_TX_IT(BSP_UART_t uart, const uint8_t *data, uint16_t size);
int32_t BSP_UART_RX_IT(BSP_UART_t uart, uint8_t *data, uint16_t size);
int32_t BSP_UART_TX_DMA(BSP_UART_t uart, const uint8_t *data, uint16_t size);
int32_t BSP_UART_RX_DMA(BSP_UART_t uart, uint8_t *data, uint16_t size);
int32_t BSP_UART_RX_DMAEx(BSP_UART_t uart, uint8_t *data, uint16_t size);

/**
 * @note  在别处可以重写
 * @param uart 端口号上方有
 */
void BSP_UART_TX_CallBack(BSP_UART_t uart);
void BSP_UART_RX_CallBack(BSP_UART_t uart);
void BSP_UART_RX_CallBackEv(BSP_UART_t uart, uint16_t size);








#endif //BSP_DRIVER_BSP_UART_H
