#ifndef TILT_H_
#define TILT_H_

#include <stdbool.h>
#include "lis3dsh.h"

/* tilt in degrees, relative to the stored zero position */
typedef struct
{
	float x;	/* positive: green side is higher than red side */
	float y;	/* positive: blue side is higher than orange side */
}tilt_t;

void tilt_reset(void);				/* restart the filter, keep the zero position */
tilt_t tilt_update(accel_t const *accel);	/* call once per loop period */
void tilt_set_zero(void);			/* the current position becomes 0 degrees */
bool tilt_is_plausible(accel_t const *accel);

#endif /* TILT_H_ */
