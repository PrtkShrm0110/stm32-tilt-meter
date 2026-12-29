# Test protocol

All values were measured on the board. The angles were read once per position.

| | |
| --- | --- |
| Date | 28 and 29 December 2026 |
| Reference for the angles | Phone inclinometer |
| Build | Debug |

## Functions

| No. | Step | Expected | Result |
| --- | --- | --- | --- |
| 1 | Start the program and look at `status.sensor_id` | 63 (0x3F) | 63, passed |
| 2 | Place the board on a level table and press the blue button | All four LEDs glow dimly | Passed, see [video](demo.mp4) |
| 3 | Lift the red side by about 10° | Only the red LED lights up | Passed, see [video](demo.mp4) |
| 4 | Lift the green side by about 10° | Only the green LED lights up | Passed, see [video](demo.mp4) |
| 5 | Lift the orange side by about 10° | Only the orange LED lights up | Passed, see [video](demo.mp4) |
| 6 | Lift the blue side by about 10° | Only the blue LED lights up | Passed, see [video](demo.mp4) |
| 7 | Tilt slowly from 0° to 30° | The LED gets brighter without steps or flicker | Passed |
| 8 | Hold the board at an angle and press the button | This position becomes zero, all LEDs glow dimly | Passed |
| 9 | Press and release the button ten times | The zero is set only when pressing, never when releasing | Passed, 0 of 10 failed |
| 10 | Set `TEST_SENSOR_FAULT` to 1 in `config.h`, build and run | Red LED blinks | Passed |
| 11 | Set it back to 0, build and run | Normal operation | Passed |

## Accuracy

Set the zero on a level surface first. Compare `status.tilt_deg.x` with a phone inclinometer. Positive angles: green side raised, negative angles: red side raised.

| Reference | Measured | Difference |
| --- | --- | --- |
| -30° | -29.0° | +1.0° |
| -20° | -19.0° | +1.0° |
| -10° | -9.8° | +0.2° |
| 0° | 0.01° | +0.01° |
| 10° | 9.8° | -0.2° |
| 20° | 19.5° | -0.5° |
| 30° | 29.6° | -0.4° |

The largest difference is 1.0°. Away from zero, all measured angles are slightly smaller than the reference.

## Run time

Let the program run for one minute and read `status.loop_time_max_us`.

| Build | Longest loop | Limit |
| --- | --- | --- |
| Debug | 526 µs | 10000 µs |
| Release | not measured | 10000 µs |
