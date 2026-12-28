/*
 * Brightness of the four user LEDs (PD12 to PD15).
 * TIM4 generates the PWM signals in hardware, so the CPU only
 * writes a new compare value when the brightness changes.
 */

#include "led_pwm.h"
#include "stm32f407_regs.h"

#define TIMER_PRESCALER	16U	/* 16 MHz / 16 = 1 MHz counter clock */
#define AF2_TIM4	2U

void led_pwm_init(void)
{
	RCC_AHB1ENR |= RCC_AHB1ENR_GPIOD;
	RCC_APB1ENR |= RCC_APB1ENR_TIM4;

	/* PD12 to PD15: alternate function mode, connected to TIM4 */
	for (uint32_t pin = 12; pin <= 15; pin++)
	{
		GPIOD->AFR[1] &= ~(0xFU << ((pin - 8U) * 4U));
		GPIOD->AFR[1] |= (AF2_TIM4 << ((pin - 8U) * 4U));
		GPIOD->MODER &= ~(3U << (pin * 2U));
		GPIOD->MODER |= (2U << (pin * 2U));
	}

	/* 1 MHz / 1000 steps = 1 kHz, too fast for the eye to see flicker */
	TIM4->PSC = TIMER_PRESCALER - 1U;
	TIM4->ARR = LED_PWM_MAX - 1U;

	/* PWM mode 1 (110) with preload for all four channels */
	TIM4->CCMR1 = (6U << 4) | (1U << 3) | (6U << 12) | (1U << 11);
	TIM4->CCMR2 = (6U << 4) | (1U << 3) | (6U << 12) | (1U << 11);

	led_pwm_set_all(0);

	TIM4->CCER = (1U << 0) | (1U << 4) | (1U << 8) | (1U << 12);	/* enable the outputs */
	TIM4->EGR = 1U;		/* load prescaler and compare values now */
	TIM4->CR1 = (1U << 7) | (1U << 0);	/* reload preload on, start */
}

void led_pwm_set(led_t led, uint32_t brightness)
{
	if (led >= LED_COUNT)
	{
		return;
	}
	if (brightness > LED_PWM_MAX)
	{
		brightness = LED_PWM_MAX;
	}
	TIM4->CCR[led] = brightness;
}

void led_pwm_set_all(uint32_t brightness)
{
	for (uint32_t led = 0; led < LED_COUNT; led++)
	{
		led_pwm_set((led_t)led, brightness);
	}
}
