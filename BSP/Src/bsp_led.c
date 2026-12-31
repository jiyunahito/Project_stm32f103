#include "bsp_led.h"

LED_t LED0 = { .port = LED0_GPIO_Port, .pin = LED0_Pin}; // GPIO 此腳位支援PWM 若改用PWM 此宣告可以不必理會
LED_t LED1 = { .port = LED1_GPIO_Port, .pin = LED1_Pin}; // GPIO

/**
 * @file bsp_led.c
 * @note active-low LEDs
 */

void LED_on(const LED_t *led)
{
    LL_GPIO_ResetOutputPin(led->port, led->pin);
}

void LED_off(const LED_t *led)
{
    LL_GPIO_SetOutputPin(led->port, led->pin);
}

void LED_toggle(const LED_t *led)
{
    LL_GPIO_TogglePin(led->port, led->pin);
}

void LED_PWM_Duty_Cycle(uint8_t duty_cycle_ratio) // 輸入0~100
{
    duty_cycle_ratio = (duty_cycle_ratio > 100) ? 100 : duty_cycle_ratio;
    uint32_t value_of_CCR = 10U * duty_cycle_ratio; // ARR = 999 總共1000 1% = 10
    // 相關timer資訊請查MX_TIM3_Init
    LL_TIM_OC_SetCompareCH2(TIM3, value_of_CCR);
}