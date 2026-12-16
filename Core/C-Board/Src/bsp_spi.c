#include "bsp_spi.h"

#include "bsp_base.h"
#include "bsp_board.h"
#include "stm32f4xx_hal_spi.h"

#define BSP_CS_STATE_ON(BSP_SPI_X_CS_X_ACTIVE)  ((BSP_SPI_X_CS_X_ACTIVE) ? GPIO_PIN_SET   : GPIO_PIN_RESET)
#define BSP_CS_STATE_OFF(BSP_SPI_X_CS_X_ACTIVE) ((BSP_SPI_X_CS_X_ACTIVE) ? GPIO_PIN_RESET : GPIO_PIN_SET  )

static const struct
{
    SPI_HandleTypeDef *hspix;
} Spi[BSP_SPI_NUMBER] = {
    {BSP_SPI_0_HANDLE},
};

static const struct
{
    GPIO_TypeDef* Port;
    uint16_t      Pin;
    GPIO_PinState ON;
    GPIO_PinState OFF;
} Cs[BSP_SPI_CS_NUMBER] = {
    {BSP_SPI_0_CS_0_GPIO_Port, BSP_SPI_0_CS_0_Pin,
        BSP_CS_STATE_ON(BSP_SPI_0_CS_0_ACTIVE), BSP_CS_STATE_OFF(BSP_SPI_0_CS_0_ACTIVE)},
    {BSP_SPI_0_CS_1_GPIO_Port, BSP_SPI_0_CS_1_Pin,
        BSP_CS_STATE_ON(BSP_SPI_0_CS_1_ACTIVE), BSP_CS_STATE_OFF(BSP_SPI_0_CS_1_ACTIVE)},
};


int32_t BSP_SPI_CS_SetPin(BSP_SPI_CS_t cs, BSP_SPI_CS_STATE_t state)
{
    if (cs >= BSP_SPI_CS_NUMBER) return BSP_ERROR;
    HAL_GPIO_WritePin(Cs[cs].Port, Cs[cs].Pin, state ?  Cs[cs].ON : Cs[cs].OFF);
    return BSP_OK;
}

int32_t BSP_SPI_TXRX(BSP_SPI_t spi, const uint8_t *tx_data, uint8_t *rx_data, uint16_t size, uint32_t timeout)
{
    if (spi >= BSP_SPI_NUMBER || Spi[spi].hspix == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_SPI_TransmitReceive(Spi[spi].hspix, tx_data, rx_data, size, timeout);
    return BSP_PARAM_CK(buf);
}