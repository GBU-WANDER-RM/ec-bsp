#ifndef BSP_DRIVER_BSP_LED_H
#define BSP_DRIVER_BSP_LED_H

/**
 * @note LED 编号，BSP_LED_NUMBER 为数量上限/越界哨兵
 */
typedef enum
{
    BSP_LED_R = 0U,
    BSP_LED_G,
    BSP_LED_B,
    BSP_LED_NUMBER
} BSP_LED_t;

/**
 * @note LED 开关状态
 */
typedef enum
{
    BSP_LED_OFF = 0,
    BSP_LED_ON,
} BSP_LED_STATE_t;

/**
 * @note 设置 LED 状态（开/关）
 * @param led LED 编号
 * @param state LED 状态
 */
void BSP_LED_SetPin(BSP_LED_t led, BSP_LED_STATE_t state);

/**
 * @note 翻转 LED 状态
 * @param led LED 编号
 */
void BSP_LED_TogglePin(BSP_LED_t led);

#endif //BSP_DRIVER_BSP_LED_H
