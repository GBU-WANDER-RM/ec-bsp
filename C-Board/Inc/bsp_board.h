#ifndef BSP_DRIVER_BSP_BOARD_H
#define BSP_DRIVER_BSP_BOARD_H

#include "main.h"
#include "usbd_cdc.h"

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
//1=高电平点亮，0=低电平点亮
#define BSP_LED_0_ACTIVE    1
#define BSP_LED_1_ACTIVE    1
#define BSP_LED_2_ACTIVE    1


//UART  Part
//句柄与 bsp_uart.h 的编号一一对应
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart3;

#define BSP_UART_0_HANDLE &huart1
#define BSP_UART_1_HANDLE &huart2
#define BSP_UART_2_HANDLE &huart3

//CAN   Part
//句柄与 bsp_can.h 的编号一一对应
extern CAN_HandleTypeDef hcan1;
extern CAN_HandleTypeDef hcan2;

#define BSP_CAN_0_HANDLE &hcan1
#define BSP_CAN_1_HANDLE &hcan2

//CAN1/CAN2 滤波器组分界，一般均分 14 个
#define BSP_CAN_FILTER_SPLIT       14U //平均分

//SPI   Part
//两路软件片选引脚（BMI088：ACCEL / GYRO）
#if (!defined CS_1_ACCEL_Pin) || (!defined CS_1_ACCEL_GPIO_Port) || \
    (!defined CS_1_GYRO_Pin)  || (!defined CS_1_GYRO_GPIO_Port)
#error "CS_Pin definition is missing in [.ioc]"
#endif

extern SPI_HandleTypeDef hspi1;

#define BSP_SPI_0_HANDLE &hspi1

#define BSP_SPI_0_CS_0_Pin CS_1_ACCEL_Pin
#define BSP_SPI_0_CS_0_GPIO_Port CS_1_ACCEL_GPIO_Port
#define BSP_SPI_0_CS_1_Pin CS_1_GYRO_Pin
#define BSP_SPI_0_CS_1_GPIO_Port CS_1_GYRO_GPIO_Port

//片选有效电平：1=高电平选中，0=低电平选中
#define BSP_SPI_0_CS_0_ACTIVE 0
#define BSP_SPI_0_CS_1_ACTIVE 0

//TIM   Part
//句柄与 bsp_tim.h 的编号一一对应
extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;
extern TIM_HandleTypeDef htim8;
extern TIM_HandleTypeDef htim14;

#define BSP_TIM_0_HANDLE &htim1
#define BSP_TIM_1_HANDLE &htim3
#define BSP_TIM_2_HANDLE &htim4
#define BSP_TIM_3_HANDLE &htim8
#define BSP_TIM_4_HANDLE &htim14

//通道掩码：某位为 1 表示该通道可用（bsp_tim.c 的通道校验用）
#define BSP_TIM_CH1_BIT (1U << 0)
#define BSP_TIM_CH2_BIT (1U << 1)
#define BSP_TIM_CH3_BIT (1U << 2)
#define BSP_TIM_CH4_BIT (1U << 3)

//各定时器已使能的通道（0U 表示纯计时定时器，无 PWM 通道）
#define BSP_TIM_0_ENCH (BSP_TIM_CH1_BIT|BSP_TIM_CH2_BIT|BSP_TIM_CH3_BIT|BSP_TIM_CH4_BIT)
#define BSP_TIM_1_ENCH (BSP_TIM_CH3_BIT)
#define BSP_TIM_2_ENCH (BSP_TIM_CH3_BIT)
#define BSP_TIM_3_ENCH (BSP_TIM_CH1_BIT|BSP_TIM_CH2_BIT|BSP_TIM_CH3_BIT)
#define BSP_TIM_4_ENCH (0U)

//FLASH Part
/* 当前有效扇区数：1MB = 12（换 2MB 器件改 24） */
#define BSP_FLASH_SECTOR_NUMBER 12U

//ADC   Part
//句柄与 bsp_adc.h 的编号一一对应
extern ADC_HandleTypeDef hadc3;
#define BSP_ADC_0_HANDLE &hadc3

//WDG   Part
//句柄与 bsp_wdg.h 的编号一一对应
extern IWDG_HandleTypeDef hiwdg;
extern WWDG_HandleTypeDef hwwdg;
#define BSP_IWDG_HANDLE &hiwdg
#define BSP_WWDG_HANDLE &hwwdg

//USB   Part
//句柄与 bsp_usb.h 的编号一一对应
extern USBD_HandleTypeDef hUsbDeviceFS;
#define BSP_USB_0_HANDLE &hUsbDeviceFS

#endif //BSP_DRIVER_BSP_BOARD_H
