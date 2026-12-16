#ifndef BSP_DRIVER_BSP_SPI_H
#define BSP_DRIVER_BSP_SPI_H
#include <stdint.h>

typedef enum
{
    BSP_SPI_0 = 0U,
    BSP_SPI_NUMBER
}BSP_SPI_t;

typedef enum
{
    BSP_SPI_0_CS_0 = 0U,
    BSP_SPI_0_CS_1 = 1U,
    BSP_SPI_CS_NUMBER
}BSP_SPI_CS_t;

typedef enum
{
    BSP_SPI_CS_RELEASE = 0U,
    BSP_SPI_CS_SELECT,
}BSP_SPI_CS_STATE_t;

int32_t BSP_SPI_CS_SetPin(BSP_SPI_CS_t cs, BSP_SPI_CS_STATE_t state);
int32_t BSP_SPI_TXRX(BSP_SPI_t spi, const uint8_t *tx_data, uint8_t *rx_data, uint16_t size, uint32_t timeout);

#endif //BSP_DRIVER_BSP_SPI_H
