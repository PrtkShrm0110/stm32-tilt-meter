/*
 * Register definitions for the peripherals used in this project.
 * Addresses and bit positions: STM32F407 reference manual (RM0090)
 * and Cortex-M4 programming manual (PM0214).
 */

#ifndef STM32F407_REGS_H_
#define STM32F407_REGS_H_

#include <stdint.h>

#define REG32(address)	(*(uint32_t volatile *)(address))

/* ---- Clock control (RCC) ---- */
#define RCC_AHB1ENR	REG32(0x40023830U)
#define RCC_APB1ENR	REG32(0x40023840U)
#define RCC_APB2ENR	REG32(0x40023844U)

#define RCC_AHB1ENR_GPIOA	(1U << 0)
#define RCC_AHB1ENR_GPIOD	(1U << 3)
#define RCC_AHB1ENR_GPIOE	(1U << 4)
#define RCC_APB1ENR_TIM4	(1U << 2)
#define RCC_APB2ENR_SPI1	(1U << 12)
#define RCC_APB2ENR_SYSCFG	(1U << 14)

/* ---- GPIO ---- */
typedef struct
{
	uint32_t volatile MODER;	/* 2 bits per pin: 00 input, 01 output, 10 alternate function */
	uint32_t volatile OTYPER;
	uint32_t volatile OSPEEDR;	/* 2 bits per pin: 00 slow ... 11 very fast */
	uint32_t volatile PUPDR;
	uint32_t volatile IDR;
	uint32_t volatile ODR;
	uint32_t volatile BSRR;		/* bits 0-15 set a pin, bits 16-31 clear it */
	uint32_t volatile LCKR;
	uint32_t volatile AFR[2];	/* 4 bits per pin: AFR[0] pins 0-7, AFR[1] pins 8-15 */
}gpio_regs_t;

#define GPIOA	((gpio_regs_t *)0x40020000U)
#define GPIOD	((gpio_regs_t *)0x40020C00U)
#define GPIOE	((gpio_regs_t *)0x40021000U)

/* ---- General-purpose timer (TIM2 to TIM5) ---- */
typedef struct
{
	uint32_t volatile CR1;
	uint32_t volatile CR2;
	uint32_t volatile SMCR;
	uint32_t volatile DIER;
	uint32_t volatile SR;
	uint32_t volatile EGR;
	uint32_t volatile CCMR1;	/* channels 1 and 2 */
	uint32_t volatile CCMR2;	/* channels 3 and 4 */
	uint32_t volatile CCER;
	uint32_t volatile CNT;
	uint32_t volatile PSC;
	uint32_t volatile ARR;
	uint32_t volatile RCR;
	uint32_t volatile CCR[4];	/* compare value of channels 1 to 4 */
}tim_regs_t;

#define TIM4	((tim_regs_t *)0x40000800U)

/* ---- SPI ---- */
typedef struct
{
	uint32_t volatile CR1;
	uint32_t volatile CR2;
	uint32_t volatile SR;
	uint32_t volatile DR;
}spi_regs_t;

#define SPI1	((spi_regs_t *)0x40013000U)

#define SPI_CR1_CPHA	(1U << 0)
#define SPI_CR1_CPOL	(1U << 1)
#define SPI_CR1_MSTR	(1U << 2)
#define SPI_CR1_BR_DIV4	(1U << 3)
#define SPI_CR1_SPE	(1U << 6)
#define SPI_CR1_SSI	(1U << 8)
#define SPI_CR1_SSM	(1U << 9)
#define SPI_SR_RXNE	(1U << 0)
#define SPI_SR_TXE	(1U << 1)
#define SPI_SR_BSY	(1U << 7)

/* ---- External interrupt line 0 ---- */
#define SYSCFG_EXTICR1	REG32(0x40013808U)
#define EXTI_IMR	REG32(0x40013C00U)
#define EXTI_RTSR	REG32(0x40013C08U)
#define EXTI_PR		REG32(0x40013C14U)
#define NVIC_ISER0	REG32(0xE000E100U)
#define EXTI0_IRQ_NUMBER	6U

/* ---- SysTick ---- */
#define SYSTICK_CTRL	REG32(0xE000E010U)
#define SYSTICK_LOAD	REG32(0xE000E014U)
#define SYSTICK_VAL	REG32(0xE000E018U)

#define SYSTICK_CTRL_ENABLE	(1U << 0)
#define SYSTICK_CTRL_TICKINT	(1U << 1)
#define SYSTICK_CTRL_CLKSOURCE	(1U << 2)

/* ---- Floating-point unit access ---- */
#define FPU_CPACR	REG32(0xE000ED88U)

/* ---- Cycle counter, used to measure the run time ---- */
#define DEBUG_DEMCR	REG32(0xE000EDFCU)
#define DWT_CTRL	REG32(0xE0001000U)
#define DWT_CYCCNT	REG32(0xE0001004U)

#endif /* STM32F407_REGS_H_ */
