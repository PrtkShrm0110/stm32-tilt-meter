/*
 * Driver for the LIS3DSH accelerometer on the Discovery board.
 * Connected to SPI1, chip select on PE3 (active low).
 */

#include "lis3dsh.h"
#include "spi1.h"
#include "stm32f407_regs.h"

#define REG_WHO_AM_I	0x0FU
#define REG_CTRL4	0x20U
#define REG_CTRL5	0x24U
#define REG_CTRL6	0x25U
#define REG_OUT_X_L	0x28U

#define WHO_AM_I_VALUE	0x3FU
#define CTRL4_VALUE	0x6FU	/* 100 Hz, block data update, X, Y and Z on */
#define CTRL5_VALUE	0xC0U	/* 50 Hz anti-aliasing filter, range +-2 g */
#define CTRL6_VALUE	0x10U	/* address counts up when reading several bytes */

#define READ_BIT	0x80U
#define G_PER_DIGIT	0.00006f	/* 0.06 mg per digit at +-2 g */

static uint8_t last_id = 0;

static void chip_select(bool active)
{
	/* BSRR changes one pin without touching the others */
	GPIOE->BSRR = active ? (1U << (3U + 16U)) : (1U << 3U);
}

static bool write_register(uint8_t address, uint8_t value)
{
	uint8_t unused;

	chip_select(true);
	bool ok = spi1_transfer(address, &unused) && spi1_transfer(value, &unused);
	chip_select(false);
	return ok;
}

static bool read_registers(uint8_t address, uint8_t *data, uint32_t length)
{
	uint8_t unused;

	chip_select(true);
	bool ok = spi1_transfer(address | READ_BIT, &unused);
	for (uint32_t i = 0; ok && (i < length); i++)
	{
		ok = spi1_transfer(0x00U, &data[i]);	/* dummy byte, only the answer matters */
	}
	chip_select(false);
	return ok;
}

bool lis3dsh_init(void)
{
	uint8_t check = 0;

	RCC_AHB1ENR |= RCC_AHB1ENR_GPIOE;
	chip_select(false);
	GPIOE->MODER &= ~(3U << 6);
	GPIOE->MODER |= (1U << 6);

	spi1_init();

	last_id = 0;
	if (!read_registers(REG_WHO_AM_I, &last_id, 1) || (last_id != WHO_AM_I_VALUE))
	{
		return false;
	}
	if (!write_register(REG_CTRL4, CTRL4_VALUE)
			|| !write_register(REG_CTRL5, CTRL5_VALUE)
			|| !write_register(REG_CTRL6, CTRL6_VALUE))
	{
		return false;
	}
	/* read one setting back to be sure that writing works */
	return read_registers(REG_CTRL4, &check, 1) && (check == CTRL4_VALUE);
}

bool lis3dsh_read(accel_t *accel)
{
	uint8_t raw[6];

	if (!read_registers(REG_OUT_X_L, raw, sizeof(raw)))
	{
		return false;
	}
	/* two bytes per axis, low byte first, two's complement */
	accel->x = (float)(int16_t)(((uint16_t)raw[1] << 8) | raw[0]) * G_PER_DIGIT;
	accel->y = (float)(int16_t)(((uint16_t)raw[3] << 8) | raw[2]) * G_PER_DIGIT;
	accel->z = (float)(int16_t)(((uint16_t)raw[5] << 8) | raw[4]) * G_PER_DIGIT;
	return true;
}

uint8_t lis3dsh_last_id(void)
{
	return last_id;
}
