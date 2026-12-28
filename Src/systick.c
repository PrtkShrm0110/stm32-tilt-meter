/*
 * 1 ms time base from the Cortex-M4 SysTick timer.
 */

#include "systick.h"
#include "config.h"
#include "stm32f407_regs.h"

/* written in the interrupt, read in the main loop, therefore volatile */
static uint32_t volatile ms_ticks = 0;

/* the name is fixed by the vector table in the startup file */
void SysTick_Handler(void)
{
	ms_ticks++;
}

void systick_init(void)
{
	SYSTICK_LOAD = (CPU_CLOCK_HZ / 1000U) - 1U;
	SYSTICK_VAL = 0;
	SYSTICK_CTRL = SYSTICK_CTRL_CLKSOURCE | SYSTICK_CTRL_TICKINT | SYSTICK_CTRL_ENABLE;
}

uint32_t systick_millis(void)
{
	return ms_ticks;
}
