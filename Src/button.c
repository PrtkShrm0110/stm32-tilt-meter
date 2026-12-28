/*
 * User button on PA0, high while pressed.
 * The interrupt only stores the time. The main loop checks after the
 * debounce time that the button is still pressed, which also rejects
 * the bouncing when it is released.
 */

#include "button.h"
#include "config.h"
#include "stm32f407_regs.h"
#include "systick.h"

static uint32_t volatile edge_time = 0;
static bool volatile edge_pending = false;

void EXTI0_IRQHandler(void)
{
	EXTI_PR = 1U;		/* writing 1 clears the request */
	edge_time = systick_millis();
	edge_pending = true;
}

void button_init(void)
{
	RCC_AHB1ENR |= RCC_AHB1ENR_GPIOA;
	RCC_APB2ENR |= RCC_APB2ENR_SYSCFG;

	GPIOA->MODER &= ~(3U << 0);	/* PA0 as input */
	SYSCFG_EXTICR1 &= ~0xFU;	/* line 0 = port A */
	EXTI_RTSR |= 1U;		/* rising edge */
	EXTI_PR = 1U;
	EXTI_IMR |= 1U;
	NVIC_ISER0 = (1U << EXTI0_IRQ_NUMBER);
}

bool button_was_pressed(void)
{
	if (!edge_pending || ((systick_millis() - edge_time) < BUTTON_DEBOUNCE_MS))
	{
		return false;
	}
	edge_pending = false;
	return (GPIOA->IDR & 1U) != 0U;
}
