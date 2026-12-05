#ifndef BSP_DRIVER_BSP_BOARD_H
#define BSP_DRIVER_BSP_BOARD_H

#include "main.h"

//HSE   Part
#define BSP_HSE_EXPECTED 25000000UL
//使用HSE时钟时的断言，如果板子不适用则删除或者自行更改conf适配项
#if (!defined HSE_VALUE)
#error "HSE no definition"
#elif (HSE_VALUE != BSP_HSE_EXPECTED)
#error "HSE definition is wrong"
#endif

//LED   Part
#if (!defined LED_0_Pin) || (!defined LED_0_GPIO_Port) || \
    (!defined LED_1_Pin) || (!defined LED_1_GPIO_Port) || \
    (!defined LED_2_Pin) || (!defined LED_2_GPIO_Port)
#error "some led's definition is missing in [.ioc]"
#endif

//使用LED需先将User Label填写成LED_X让后在此处例化
#define BSP_LED_0_Pin       LED_0_Pin
#define BSP_LED_0_GPIO_Port LED_0_GPIO_Port
#define BSP_LED_1_Pin       LED_1_Pin
#define BSP_LED_1_GPIO_Port LED_1_GPIO_Port
#define BSP_LED_2_Pin       LED_2_Pin
#define BSP_LED_2_GPIO_Port LED_2_GPIO_Port
//完成有效设置之后跳转到bsp_led.c补齐定义
#define BSP_LED_0_ACTIVE    1
#define BSP_LED_1_ACTIVE    1
#define BSP_LED_2_ACTIVE    1


//UART  Part
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart3;

#define BSP_UART_0_HANDLE &huart1
#define BSP_UART_1_HANDLE &huart2
#define BSP_UART_2_HANDLE &huart3


//CAN   Part
//SPI   Part
//PWM   Part







//FLASH Part

#endif //BSP_DRIVER_BSP_BOARD_H
