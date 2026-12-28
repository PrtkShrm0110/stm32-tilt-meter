#ifndef BUTTON_H_
#define BUTTON_H_

#include <stdbool.h>

void button_init(void);
bool button_was_pressed(void);	/* true once per press */

#endif /* BUTTON_H_ */
