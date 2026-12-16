#include "bsp_led.h"
#include "bsp_board.h"

/**
 *
 * @param BSP_LED_X_ACTIVE 各个LED的有效设置
 */
#define BSP_LED_STATE_ON(BSP_LED_X_ACTIVE)  ((BSP_LED_X_ACTIVE) ? GPIO_PIN_SET   : GPIO_PIN_RESET)
#define BSP_LED_STATE_OFF(BSP_LED_X_ACTIVE) ((BSP_LED_X_ACTIVE) ? GPIO_PIN_RESET : GPIO_PIN_SET  )

/**
 * @note 利用LED_NUMBER进行例化端口写入板程序flash
 */
static const struct
{
    GPIO_TypeDef* Port;
    uint16_t      Pin;
    GPIO_PinState ON;
    GPIO_PinState OFF;
} Led[BSP_LED_NUMBER] =
{
    {BSP_LED_0_GPIO_Port, BSP_LED_0_Pin, \
        BSP_LED_STATE_ON(BSP_LED_0_ACTIVE), BSP_LED_STATE_OFF(BSP_LED_0_ACTIVE)},
    {BSP_LED_1_GPIO_Port, BSP_LED_1_Pin, \
        BSP_LED_STATE_ON(BSP_LED_1_ACTIVE), BSP_LED_STATE_OFF(BSP_LED_1_ACTIVE)},
    {BSP_LED_2_GPIO_Port, BSP_LED_2_Pin, \
        BSP_LED_STATE_ON(BSP_LED_2_ACTIVE), BSP_LED_STATE_OFF(BSP_LED_2_ACTIVE)},
};


/**
 *
 * @note 设置LED状态（开/关）
 * @param led LED的类型
 * @param state LED的状态
 */
void BSP_LED_SetPin(BSP_LED_t led, BSP_LED_STATE_t state)
{
    if (led >= BSP_LED_NUMBER) return;
    HAL_GPIO_WritePin(Led[led].Port, Led[led].Pin, (state ? Led[led].ON : Led[led].OFF));
}

/**
 *
 * @note 翻转LED
 * @param led LED的类型
 */
void BSP_LED_TogglePin(BSP_LED_t led)
{
    if (led >= BSP_LED_NUMBER) return;
    HAL_GPIO_TogglePin(Led[led].Port, Led[led].Pin);
}
