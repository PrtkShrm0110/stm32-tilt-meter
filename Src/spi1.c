/*
 * SPI1 as master on PA5 (clock), PA6 (data in) and PA7 (data out).
 * The chip select pin belongs to the sensor driver.
 */

#include "spi1.h"
#include "stm32f407_regs.h"

#define AF5_SPI1	5U
#define SPI_TIMEOUT	1000U	/* loop passes, much longer than one byte takes */

void spi1_init(void)
{
	RCC_AHB1ENR |= RCC_AHB1ENR_GPIOA;
	RCC_APB2ENR |= RCC_APB2ENR_SPI1;

	for (uint32_t pin = 5; pin <= 7; pin++)
	{
		GPIOA->AFR[0] &= ~(0xFU << (pin * 4U));
		GPIOA->AFR[0] |= (AF5_SPI1 << (pin * 4U));
		GPIOA->OSPEEDR |= (2U << (pin * 2U));
		GPIOA->MODER &= ~(3U << (pin * 2U));
		GPIOA->MODER |= (2U << (pin * 2U));
	}

	/*
	 * Mode 3: the clock idles high and data is read on the rising edge.
	 * 16 MHz / 4 = 4 MHz, the sensor allows up to 10 MHz.
	 * SSM and SSI: chip select is controlled by software.
	 */
	SPI1->CR1 = SPI_CR1_CPOL | SPI_CR1_CPHA | SPI_CR1_MSTR | SPI_CR1_BR_DIV4
			| SPI_CR1_SSM | SPI_CR1_SSI;
	(void)SPI1->DR;		/* throw away old data after a failed transfer */
	SPI1->CR1 |= SPI_CR1_SPE;
}

/* waits until the flag has the wanted level, but never forever */
static bool wait_for_flag(uint32_t flag, bool level)
{
	for (uint32_t i = 0; i < SPI_TIMEOUT; i++)
	{
		if (((SPI1->SR & flag) != 0U) == level)
		{
			return true;
		}
	}
	return false;
}

bool spi1_transfer(uint8_t send, uint8_t *received)
{
	if (!wait_for_flag(SPI_SR_TXE, true))
	{
		return false;
	}
	/* 8-bit access, because the frame size is 8 bits */
	*(uint8_t volatile *)&SPI1->DR = send;

	if (!wait_for_flag(SPI_SR_RXNE, true))
	{
		return false;
	}
	*received = *(uint8_t volatile *)&SPI1->DR;

	return wait_for_flag(SPI_SR_BSY, false);
}
