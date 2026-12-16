#include "bsp_base.h"
#include "bsp_delay.h"
#include "stm32f4xx_hal.h"

/**
 * @note 使能 DWT 周期计数器，使用 DWT 延时前必须调用
 */
void BSP_MicrosecondDelay_DWT_Init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk; // 开启 TRC
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;            // 开启 CYCCNT 计数器
}

/**
 * @note DWT 微秒级延时，精度高、需先初始化
 * @param us 延时的微秒数
 * @return BSP_OK / BSP_INIT_FAILED（DWT 未使能）
 */
int32_t BSP_MicrosecondDelay_DWT(uint32_t us)
{
    if ((DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk) == 0U) {
        return BSP_INIT_FAILED;
    }
    uint32_t startTick = DWT->CYCCNT;
    uint32_t delayTicks = us * (SystemCoreClock / 1000000);
    while ((DWT->CYCCNT - startTick) < delayTicks);
    return BSP_OK;
}

/**
 * @note SysTick 微秒级延时，无需初始化、可长时间延时，精度低于 DWT
 * @param us 延时的微秒数
 */
void BSP_MicrosecondDelay_SysTick(uint32_t us)
{
    if (us >= 1000U)
    {
        HAL_Delay(us / 1000U);
        us %= 1000U;
    }
    uint32_t remaining = us * (SystemCoreClock / 1000000U);
    const uint32_t period = SysTick->LOAD + 1U;
    uint32_t previous = SysTick->VAL;
    while (remaining != 0U)
    {
        uint32_t current = SysTick->VAL;
        uint32_t elapsed = previous >= current ? previous - current : previous + period - current;
        remaining = elapsed < remaining ? remaining - elapsed : 0U;
        previous = current;
    }
}
