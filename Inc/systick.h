#ifndef SYSTICK_H_
#define SYSTICK_H_

#include <stdint.h>

void systick_init(void);
uint32_t systick_millis(void);	/* time since start in ms, overflows after about 49 days */

#endif /* SYSTICK_H_ */
