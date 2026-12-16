#ifndef BSP_DRIVER_BSP_DELAY_H
#define BSP_DRIVER_BSP_DELAY_H
#include <stdint.h>
void BSP_MicrosecondDelay_DWT_Init(void);
int32_t BSP_MicrosecondDelay_DWT(uint32_t us);
void BSP_MicrosecondDelay_SysTick(uint32_t us);
#endif //BSP_DRIVER_BSP_DELAY_H
