/*
 * Digital tilt meter for the STM32F407G-DISC1 Discovery board.
 *
 * Tilted:        the LED on the raised side gets brighter with the angle
 * Level:         all four LEDs glow dimly
 * Blue button:   the current position becomes the zero position
 * Sensor fault:  the red LED blinks and the sensor is restarted every second
 */

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include "button.h"
#include "config.h"
#include "led_pwm.h"
#include "lis3dsh.h"
#include "stm32f407_regs.h"
#include "systick.h"
#include "tilt.h"

#define DIM_BRIGHTNESS	15U

typedef enum
{
	STATE_MEASURING = 0,
	STATE_SENSOR_FAULT
}state_t;

/* open "status" in the Live Expressions view of the debugger to follow the values */
typedef struct
{
	state_t state;
	tilt_t tilt_deg;
	accel_t accel_g;
	uint8_t sensor_id;
	uint32_t loop_time_us;
	uint32_t loop_time_max_us;
	uint32_t fault_count;
}status_t;

static status_t volatile status;
static uint32_t last_good_time = 0;
static uint32_t last_retry_time = 0;

/* lights one LED of a pair, depending on the direction of the tilt */
static void show_axis(float angle, led_t positive_led, led_t negative_led)
{
	float share = fabsf(angle) / FULL_BRIGHTNESS_DEG;
	uint32_t brightness = 0;

	if (share > 1.0f)
	{
		share = 1.0f;
	}
	if (fabsf(angle) > LEVEL_TOLERANCE_DEG)
	{
		/* squared, because the eye sees small changes better in the dark */
		brightness = DIM_BRIGHTNESS
				+ (uint32_t)((float)(LED_PWM_MAX - DIM_BRIGHTNESS) * share * share);
	}

	led_pwm_set(positive_led, (angle > 0.0f) ? brightness : 0U);
	led_pwm_set(negative_led, (angle > 0.0f) ? 0U : brightness);
}

static void show_tilt(tilt_t tilt)
{
	if ((fabsf(tilt.x) <= LEVEL_TOLERANCE_DEG) && (fabsf(tilt.y) <= LEVEL_TOLERANCE_DEG))
	{
		led_pwm_set_all(DIM_BRIGHTNESS);
		return;
	}
#if LED_ON_RAISED_SIDE
	show_axis(tilt.x, LED_GREEN, LED_RED);
	show_axis(tilt.y, LED_BLUE, LED_ORANGE);
#else
	show_axis(tilt.x, LED_RED, LED_GREEN);
	show_axis(tilt.y, LED_ORANGE, LED_BLUE);
#endif
}

static void show_fault(uint32_t now)
{
	bool const on = ((now / FAULT_BLINK_MS) % 2U) == 0U;

	led_pwm_set_all(0);
	led_pwm_set(LED_RED, on ? LED_PWM_MAX : 0U);
}

static bool start_sensor(void)
{
	bool const ok = lis3dsh_init();

	status.sensor_id = lis3dsh_last_id();
	return ok;
}

static void enter_fault(uint32_t now)
{
	status.state = STATE_SENSOR_FAULT;
	status.fault_count++;
	last_retry_time = now;
}

static void measure(uint32_t now)
{
	accel_t accel = {0.0f, 0.0f, 0.0f};
	bool ok = lis3dsh_read(&accel);

#if TEST_SENSOR_FAULT
	ok = false;
#endif

	if (ok && tilt_is_plausible(&accel))
	{
		tilt_t const tilt = tilt_update(&accel);

		last_good_time = now;
		status.accel_g.x = accel.x;
		status.accel_g.y = accel.y;
		status.accel_g.z = accel.z;
		status.tilt_deg.x = tilt.x;
		status.tilt_deg.y = tilt.y;
		show_tilt(tilt);
	}
	else if ((now - last_good_time) >= FAULT_DELAY_MS)
	{
		enter_fault(now);
	}
}

static void handle_fault(uint32_t now)
{
	show_fault(now);

	if ((now - last_retry_time) >= SENSOR_RETRY_MS)
	{
		last_retry_time = now;
		if (start_sensor())
		{
			tilt_reset();
			last_good_time = now;
			status.state = STATE_MEASURING;
		}
	}
}

/*
 * Called by the startup file before main. The Release build uses the
 * floating-point unit, which is switched off after reset.
 */
void SystemInit(void)
{
	FPU_CPACR |= (0xFU << 20);
	__asm volatile ("dsb\n\tisb");
}

int main(void)
{
	uint32_t last_loop_time;

	/* switch on the cycle counter for the run time measurement */
	DEBUG_DEMCR |= (1U << 24);
	DWT_CYCCNT = 0;
	DWT_CTRL |= 1U;

	systick_init();
	led_pwm_init();
	button_init();

	/* give the sensor time to start after power-up */
	while (systick_millis() < 20U)
	{
	}

	status.state = STATE_MEASURING;
	last_good_time = systick_millis();
	if (!start_sensor())
	{
		enter_fault(systick_millis());
	}

	last_loop_time = systick_millis();
	while (1)
	{
		uint32_t const now = systick_millis();

		if ((now - last_loop_time) >= LOOP_PERIOD_MS)
		{
			uint32_t const start_cycles = DWT_CYCCNT;

			last_loop_time += LOOP_PERIOD_MS;

			bool const pressed = button_was_pressed();
			if (status.state == STATE_MEASURING)
			{
				if (pressed)
				{
					tilt_set_zero();
				}
				measure(now);
			}
			else
			{
				handle_fault(now);
			}

			status.loop_time_us = (DWT_CYCCNT - start_cycles) / (CPU_CLOCK_HZ / 1000000U);
			if (status.loop_time_us > status.loop_time_max_us)
			{
				status.loop_time_max_us = status.loop_time_us;
			}
		}
	}
}
