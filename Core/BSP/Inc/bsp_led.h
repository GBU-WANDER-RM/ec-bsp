#ifndef BSP_DRIVER_BSP_LED_H
#define BSP_DRIVER_BSP_LED_H

typedef enum
{
    BSP_LED_R = 0U,
    BSP_LED_G,
    BSP_LED_B,
    BSP_LED_NUMBER
} BSP_LED_t;

typedef enum
{
    BSP_LED_OFF = 0,
    BSP_LED_ON,
} BSP_LED_STATE_t;

void BSP_LED_SetPin(BSP_LED_t led, BSP_LED_STATE_t state);
void BSP_LED_TogglePin(BSP_LED_t led);

#endif //BSP_DRIVER_BSP_LED_H