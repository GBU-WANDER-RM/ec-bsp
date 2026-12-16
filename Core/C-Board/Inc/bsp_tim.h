#ifndef BSP_DRIVER_BSP_TIM_H
#define BSP_DRIVER_BSP_TIM_H
#include <stdint.h>


typedef enum
{
    BSP_TIM_0 = 0U,
    BSP_TIM_1,
    BSP_TIM_2,
    BSP_TIM_3,
    BSP_TIM_4,
    BSP_TIM_NUMBER
}BSP_TIM_t;

typedef enum
{
    BSP_TIM_CH1 = 0U,
    BSP_TIM_CH2,
    BSP_TIM_CH3,
    BSP_TIM_CH4,
    BSP_TIM_CH_NUMBER
} BSP_TIM_CH_t;

int32_t BSP_TIM_Start(BSP_TIM_t tim);
int32_t BSP_TIM_Stop(BSP_TIM_t tim);
int32_t BSP_TIM_Start_IT(BSP_TIM_t tim);
int32_t BSP_TIM_Stop_IT(BSP_TIM_t tim);
int32_t BSP_TIM_Start_InputCapture(BSP_TIM_t tim, BSP_TIM_CH_t channel);
int32_t BSP_TIM_Stop_InputCapture(BSP_TIM_t tim, BSP_TIM_CH_t channel);
int32_t BSP_TIM_Start_InputCapture_IT(BSP_TIM_t tim, BSP_TIM_CH_t channel);
int32_t BSP_TIM_Stop_InputCapture_IT(BSP_TIM_t tim, BSP_TIM_CH_t channel);
int32_t BSP_TIM_Start_Encoder(BSP_TIM_t tim);
int32_t BSP_TIM_Stop_Encoder(BSP_TIM_t tim);
int32_t BSP_TIM_Start_PWM(BSP_TIM_t tim, BSP_TIM_CH_t channel);
int32_t BSP_TIM_Stop_PWM(BSP_TIM_t tim, BSP_TIM_CH_t channel);
int32_t BSP_TIM_Get_Counter(BSP_TIM_t tim, int32_t *counter);
int32_t BSP_TIM_Set_Counter(BSP_TIM_t tim, const int32_t *counter);
int32_t BSP_TIM_Set_Prescaler(BSP_TIM_t tim, const int32_t *counter);
int32_t BSP_TIM_Get_Autoreload(BSP_TIM_t tim, int32_t *counter);
int32_t BSP_TIM_Set_Autoreload(BSP_TIM_t tim, const int32_t *counter);

void BSP_TIM_CallBack_InputCapture(BSP_TIM_t tim);
void BSP_TIM_CallBack_PeriodElapsed(BSP_TIM_t tim);


#endif //BSP_DRIVER_BSP_TIM_H