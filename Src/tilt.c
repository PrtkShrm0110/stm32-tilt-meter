/*
 * Tilt calculation. This file uses no registers, so it also compiles on a PC.
 *
 * When the board stands still, the sensor measures only gravity. The way
 * gravity is split between the axes gives the angle. Movement adds
 * acceleration, which is why the signal is filtered first.
 */

#include "tilt.h"
#include <math.h>
#include "config.h"

#define DEG_PER_RAD	57.29578f
#define LOOP_PERIOD_S	((float)LOOP_PERIOD_MS / 1000.0f)

static accel_t filtered;
static bool filter_running = false;
static tilt_t absolute;
static tilt_t zero;

void tilt_reset(void)
{
	filter_running = false;
}

tilt_t tilt_update(accel_t const *accel)
{
	tilt_t relative;

	if (!filter_running)
	{
		filtered = *accel;	/* start at the first value instead of at zero */
		filter_running = true;
	}
	else
	{
		/* first-order low-pass filter */
		float const gain = LOOP_PERIOD_S / (FILTER_TIME_S + LOOP_PERIOD_S);

		filtered.x += gain * (accel->x - filtered.x);
		filtered.y += gain * (accel->y - filtered.y);
		filtered.z += gain * (accel->z - filtered.z);
	}

	absolute.x = DEG_PER_RAD * atan2f(filtered.x,
			sqrtf((filtered.y * filtered.y) + (filtered.z * filtered.z)));
	absolute.y = DEG_PER_RAD * atan2f(filtered.y,
			sqrtf((filtered.x * filtered.x) + (filtered.z * filtered.z)));

	relative.x = absolute.x - zero.x;
	relative.y = absolute.y - zero.y;
	return relative;
}

void tilt_set_zero(void)
{
	zero = absolute;
}

bool tilt_is_plausible(accel_t const *accel)
{
	float const total = sqrtf((accel->x * accel->x) + (accel->y * accel->y)
			+ (accel->z * accel->z));

	return (total >= PLAUSIBLE_MIN_G) && (total <= PLAUSIBLE_MAX_G);
}
