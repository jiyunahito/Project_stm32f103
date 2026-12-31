#ifndef BSP_LED_H
#define BSP_LED_H

#include <main.h>

/********************************************/
/* PB5 => LED0, PE5 => LED1                 */
/* PB5 -> TIM3_CH2(PWM)                     */
/********************************************/
#define LED_EXECUTE_INTERVAL 500U // LED最少幾ms執行一次

typedef struct{
    GPIO_TypeDef *port;
    uint16_t pin;
} LED_t;

extern LED_t LED0;
extern LED_t LED1;

void LED_on(const LED_t *led);
void LED_off(const LED_t *led);
void LED_toggle(const LED_t *led);
void LED_PWM_Duty_Cycle(uint8_t duty_cycle_ratio);

#endif