#ifndef LED_PWM_H_
#define LED_PWM_H_

#include <stdint.h>

#define LED_PWM_MAX	1000U

/* the order matches the channels of TIM4 */
typedef enum
{
	LED_GREEN = 0,	/* PD12 */
	LED_ORANGE,	/* PD13 */
	LED_RED,	/* PD14 */
	LED_BLUE,	/* PD15 */
	LED_COUNT
}led_t;

void led_pwm_init(void);
void led_pwm_set(led_t led, uint32_t brightness);	/* 0 = off, LED_PWM_MAX = fully on */
void led_pwm_set_all(uint32_t brightness);

#endif /* LED_PWM_H_ */
