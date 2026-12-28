#ifndef SPI1_H_
#define SPI1_H_

#include <stdbool.h>
#include <stdint.h>

void spi1_init(void);

/* sends one byte and stores the byte received at the same time, false on timeout */
bool spi1_transfer(uint8_t send, uint8_t *received);

#endif /* SPI1_H_ */
