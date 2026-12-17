#ifndef BSP_DRIVER_BSP_SPI_H
#define BSP_DRIVER_BSP_SPI_H
#include <stdint.h>

/**
 * @note SPI 编号，BSP_SPI_NUMBER 为数量上限/越界哨兵
 */
typedef enum
{
    BSP_SPI_0 = 0U,
    BSP_SPI_NUMBER
}BSP_SPI_t;

/**
 * @note 软件片选编号，BSP_SPI_CS_NUMBER 为数量上限/越界哨兵
 */
typedef enum
{
    BSP_SPI_0_CS_0 = 0U,
    BSP_SPI_0_CS_1 = 1U,
    BSP_SPI_CS_NUMBER
}BSP_SPI_CS_t;

/**
 * @note 片选逻辑状态：SELECT 选中，RELEASE 释放（物理电平由 board.h 有效电平决定）
 */
typedef enum
{
    BSP_SPI_CS_RELEASE = 0U,
    BSP_SPI_CS_SELECT,
}BSP_SPI_CS_STATE_t;

/**
 * @note 设置片选状态
 * @param cs 片选编号
 * @param state 选中/释放
 * @return BSP_OK / BSP_ERROR
 */
int32_t BSP_SPI_CS_SetPin(BSP_SPI_CS_t cs, BSP_SPI_CS_STATE_t state);

/**
 * @note SPI 全双工收发
 * @param spi SPI 编号
 * @param tx_data 发送数据
 * @param rx_data 接收数据
 * @param size 字节数
 * @param timeout 超时时间（ms）
 * @return BSP_OK / BSP_ERROR / BSP_BUSY / BSP_TIMEOUT
 */
int32_t BSP_SPI_TXRX(BSP_SPI_t spi, const uint8_t *tx_data, uint8_t *rx_data, uint16_t size, uint32_t timeout);

#endif //BSP_DRIVER_BSP_SPI_H
