#include "bsp_tim.h"
#include "bsp_base.h"
#include "bsp_board.h"
#include "main.h"

static const struct
{
    TIM_HandleTypeDef *htimx;
    uint32_t en_ch;
} Tim[BSP_TIM_NUMBER] =
{
    {BSP_TIM_0_HANDLE, BSP_TIM_0_ENCH},
    {BSP_TIM_1_HANDLE, BSP_TIM_1_ENCH},
    {BSP_TIM_2_HANDLE, BSP_TIM_2_ENCH},
    {BSP_TIM_3_HANDLE, BSP_TIM_3_ENCH},
    {BSP_TIM_4_HANDLE, BSP_TIM_4_ENCH},
};

static const uint32_t HAL_CH[BSP_TIM_CH_NUMBER] =
{
    TIM_CHANNEL_1, TIM_CHANNEL_2, TIM_CHANNEL_3, TIM_CHANNEL_4
};

__weak void BSP_TIM_CallBack_InputCapture(BSP_TIM_t tim)  { (void)tim; }
__weak void BSP_TIM_CallBack_PeriodElapsed(BSP_TIM_t tim) { (void)tim; }

static int32_t BSP_TIM_CH_CK(BSP_TIM_t tim, BSP_TIM_CH_t channel)
{
    if (tim >= BSP_TIM_NUMBER)                    return BSP_ERROR;
    if (channel >= BSP_TIM_CH_NUMBER)             return BSP_ERROR;
    if ((Tim[tim].en_ch & (1U << channel)) == 0U) return BSP_ERROR;
    return BSP_OK;
}

static BSP_TIM_t BSP_TIM_Find(TIM_HandleTypeDef *htim)
{
    for (BSP_TIM_t i = 0; i < BSP_TIM_NUMBER; i++) {
        if (Tim[i].htimx == htim) return i;
    }
    return BSP_TIM_NUMBER;
}

/*-------------------------------开关区-----------------------------------*/
int32_t BSP_TIM_Start(BSP_TIM_t tim)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_Base_Start(Tim[tim].htimx);
    return BSP_PARAM_CK(buf);
}

int32_t BSP_TIM_Stop(BSP_TIM_t tim)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_Base_Stop(Tim[tim].htimx);
    return BSP_PARAM_CK(buf);
}

int32_t BSP_TIM_Start_IT(BSP_TIM_t tim)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_Base_Start_IT(Tim[tim].htimx);
    return BSP_PARAM_CK(buf);
}

int32_t BSP_TIM_Stop_IT(BSP_TIM_t tim)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_Base_Stop_IT(Tim[tim].htimx);
    return BSP_PARAM_CK(buf);
}

int32_t BSP_TIM_Start_InputCapture(BSP_TIM_t tim, BSP_TIM_CH_t channel)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    if (BSP_TIM_CH_CK(tim, channel) != BSP_OK)    return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_IC_Start(Tim[tim].htimx, HAL_CH[channel]);
    return BSP_PARAM_CK(buf);
}

int32_t BSP_TIM_Stop_InputCapture(BSP_TIM_t tim, BSP_TIM_CH_t channel)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    if (BSP_TIM_CH_CK(tim, channel) != BSP_OK)    return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_IC_Stop(Tim[tim].htimx, HAL_CH[channel]);
    return BSP_PARAM_CK(buf);
}

int32_t BSP_TIM_Start_InputCapture_IT(BSP_TIM_t tim, BSP_TIM_CH_t channel)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    if (BSP_TIM_CH_CK(tim, channel) != BSP_OK)    return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_IC_Start_IT(Tim[tim].htimx, HAL_CH[channel]);
    return BSP_PARAM_CK(buf);
}

int32_t BSP_TIM_Stop_InputCapture_IT(BSP_TIM_t tim, BSP_TIM_CH_t channel)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    if (BSP_TIM_CH_CK(tim, channel) != BSP_OK)    return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_IC_Stop_IT(Tim[tim].htimx, HAL_CH[channel]);
    return BSP_PARAM_CK(buf);
}

int32_t BSP_TIM_Start_Encoder(BSP_TIM_t tim)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_Encoder_Start(Tim[tim].htimx, TIM_CHANNEL_ALL);
    return BSP_PARAM_CK(buf);
}

int32_t BSP_TIM_Stop_Encoder(BSP_TIM_t tim)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_Encoder_Stop(Tim[tim].htimx, TIM_CHANNEL_ALL);
    return BSP_PARAM_CK(buf);
}

int32_t BSP_TIM_Start_PWM(BSP_TIM_t tim, BSP_TIM_CH_t channel)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    if (BSP_TIM_CH_CK(tim, channel) != BSP_OK) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_PWM_Start(Tim[tim].htimx, HAL_CH[channel]);
    return BSP_PARAM_CK(buf);
}

int32_t BSP_TIM_Stop_PWM(BSP_TIM_t tim, BSP_TIM_CH_t channel)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL) return BSP_ERROR;
    if (BSP_TIM_CH_CK(tim, channel) != BSP_OK) return BSP_ERROR;
    HAL_StatusTypeDef buf = HAL_TIM_PWM_Stop(Tim[tim].htimx, HAL_CH[channel]);
    return BSP_PARAM_CK(buf);
}

/*-------------------------------数据区-----------------------------------*/
int32_t BSP_TIM_Get_Counter(BSP_TIM_t tim, int32_t *counter)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL || counter == NULL) return BSP_ERROR;
    *counter = __HAL_TIM_GET_COUNTER(Tim[tim].htimx);
    return BSP_OK;
}

int32_t BSP_TIM_Set_Counter(BSP_TIM_t tim, const int32_t *counter)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL || counter == NULL) return BSP_ERROR;
    __HAL_TIM_SET_COUNTER(Tim[tim].htimx, *counter);
    return BSP_OK;
}

int32_t BSP_TIM_Set_Prescaler(BSP_TIM_t tim, const int32_t *counter)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL || counter == NULL) return BSP_ERROR;
    __HAL_TIM_SET_PRESCALER(Tim[tim].htimx, *counter);
    return BSP_OK;
}

int32_t BSP_TIM_Get_Autoreload(BSP_TIM_t tim, int32_t *counter)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL || counter == NULL) return BSP_ERROR;
    *counter = __HAL_TIM_GET_AUTORELOAD(Tim[tim].htimx);
    return BSP_OK;
}

int32_t BSP_TIM_Set_Autoreload(BSP_TIM_t tim, const int32_t *counter)
{
    if (tim >= BSP_TIM_NUMBER || Tim[tim].htimx == NULL || counter == NULL) return BSP_ERROR;
    __HAL_TIM_SET_AUTORELOAD(Tim[tim].htimx, *counter);
    return BSP_OK;
}

/*-------------------------------回调区-----------------------------------*/
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    BSP_TIM_t tim = BSP_TIM_Find(htim);
    if (tim < BSP_TIM_NUMBER)
    {
        BSP_TIM_CallBack_InputCapture(tim);
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    BSP_TIM_t tim = BSP_TIM_Find(htim);
    if (tim < BSP_TIM_NUMBER)
    {
        BSP_TIM_CallBack_PeriodElapsed(tim);
    }
}