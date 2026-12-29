# Digital tilt meter on the STM32F407

A bare-metal C project for the STM32F407G-DISC1 Discovery board. It measures how far the board is tilted and shows the direction and angle with the four LEDs, like the bubble in a spirit level.

https://github.com/user-attachments/assets/0af8dc10-c6a0-4491-856e-cb79cf4a53bb

The board is tilted to all four sides, and the LED on the raised side lights up. The red LED next to the USB connector only shows that the board has power. The video is also stored in [docs/demo.mp4](docs/demo.mp4).

The drivers write directly to the registers. The project uses no HAL and no other driver library, and needs no parts besides the board.

## What it does

| Situation | Reaction |
| --- | --- |
| Board is tilted | The LED on the raised side gets brighter with the angle, fully on at 30° |
| Board is level (within 1°) | All four LEDs glow dimly |
| Blue button is pressed | The current position becomes the new zero |
| Sensor stops answering for 200 ms | Red LED blinks, the sensor is restarted every second |

## How it works

```
accelerometer --SPI--> low-pass filter --> angle --> LED brightness (PWM)
                                             ^
                        blue button (interrupt) sets the zero position
```

A SysTick interrupt provides a 1 ms time base. The main loop runs the measurement every 10 ms and never waits for a fixed time.

| File | Task |
| --- | --- |
| `Src/main.c` | State machine, LED display, fault reaction |
| `Src/lis3dsh.c` | Driver for the LIS3DSH accelerometer |
| `Src/spi1.c` | SPI master with timeouts |
| `Src/led_pwm.c` | LED brightness with the four PWM channels of TIM4 |
| `Src/button.c` | Button interrupt and debouncing |
| `Src/systick.c` | 1 ms time base |
| `Src/tilt.c` | Filter and angle calculation, independent of the hardware |
| `Inc/config.h` | All values that can be tuned |

## Pins

| Function | Pins | Peripheral |
| --- | --- | --- |
| LEDs green, orange, red, blue | PD12, PD13, PD14, PD15 | TIM4 channels 1 to 4 |
| Accelerometer clock, data in, data out | PA5, PA6, PA7 | SPI1 |
| Accelerometer chip select | PE3 | GPIO |
| Blue button | PA0 | EXTI line 0 |

## Design decisions

- **Filter:** the sensor can't tell gravity from movement. A low-pass filter with a time constant of 0.1 s removes short shocks but still follows a tilt quickly.
- **Zero position:** the sensor's offset is typically 40 mg, which is about 2.3°. Setting the zero with the button removes this error near the zero position.
- **Timeouts:** every wait in the SPI driver ends after a limited number of tries, so a missing sensor can't block the program.
- **Plausibility check:** standing still, the total acceleration must be about 1 g. Values far outside this range count as a sensor fault.

## Build and run

1. In STM32CubeIDE, choose **File > Import > General > Existing Projects into Workspace** and select this folder.
2. Build the project and connect the board over USB.
3. Choose **Run > Debug As > STM32 C/C++ Application**.
4. To watch the values, add `status` to the **Live Expressions** view.

## Results

Measured on the board with the Debug build:

| Value | Result |
| --- | --- |
| Largest difference to a phone inclinometer, at ±10°, ±20° and ±30° | 1.0° |
| Longest run time of one loop | 526 µs of the 10 ms available |

All steps and readings are in the [test protocol](docs/test-protocol.md).

## Known limits

- Fast movement still disturbs the angle for a moment. A gyroscope would solve this.
- The zero position is lost when the board is switched off.
- The angles are most accurate below about 45°.
- Older versions of the board carry a different accelerometer (LIS302DL), which this driver doesn't support.

## Third-party files

STM32CubeIDE generated the startup file, linker script, `syscalls.c` and `sysmem.c`. STMicroelectronics' notices in these files are unchanged.
