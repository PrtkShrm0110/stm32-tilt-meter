/*
 * All values that can be tuned without touching the code.
 */

#ifndef CONFIG_H_
#define CONFIG_H_

#define CPU_CLOCK_HZ		16000000U	/* internal oscillator, the default after reset */

#define LOOP_PERIOD_MS		10U		/* one measurement every 10 ms */
#define FILTER_TIME_S		0.1f		/* larger = calmer, but slower */

#define LEVEL_TOLERANCE_DEG	1.0f		/* inside this range the board counts as level */
#define FULL_BRIGHTNESS_DEG	30.0f		/* tilt at which an LED is fully on */

#define LED_ON_RAISED_SIDE	1		/* 1: raised side lights up, 0: lower side */

#define BUTTON_DEBOUNCE_MS	30U

#define PLAUSIBLE_MIN_G		0.3f		/* total acceleration outside this range */
#define PLAUSIBLE_MAX_G		2.5f		/* for FAULT_DELAY_MS is a sensor fault */
#define FAULT_DELAY_MS		200U
#define SENSOR_RETRY_MS		1000U
#define FAULT_BLINK_MS		250U

#define TEST_SENSOR_FAULT	0		/* set to 1 to test the fault reaction */

#endif /* CONFIG_H_ */
