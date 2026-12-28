# Test protocol

Fill in the empty cells with values measured on the board.

| | |
| --- | --- |
| Date | |
| Reference for the angles | |
| Build | Debug / Release |

## Functions

| No. | Step | Expected | Result |
| --- | --- | --- | --- |
| 1 | Start the program and look at `status.sensor_id` | 63 (0x3F) | |
| 2 | Place the board on a level table and press the blue button | All four LEDs glow dimly | |
| 3 | Lift the red side by about 10° | Only the green LED lights up | |
| 4 | Lift the green side by about 10° | Only the red LED lights up | |
| 5 | Lift the orange side by about 10° | Only the blue LED lights up | |
| 6 | Lift the blue side by about 10° | Only the orange LED lights up | |
| 7 | Tilt slowly from 0° to 30° | The LED gets brighter without steps or flicker | |
| 8 | Hold the board at an angle and press the button | This position becomes zero, all LEDs glow dimly | |
| 9 | Press and release the button ten times | The zero is set only when pressing, never when releasing | |
| 10 | Set `TEST_SENSOR_FAULT` to 1 in `config.h`, build and run | Red LED blinks | |
| 11 | Set it back to 0, build and run | Normal operation | |

## Accuracy

Set the zero on a level surface first. Compare `status.tilt_deg.x` with a phone inclinometer.

| Reference | Measured | Difference |
| --- | --- | --- |
| -30° | | |
| -20° | | |
| -10° | | |
| 0° | | |
| 10° | | |
| 20° | | |
| 30° | | |

## Run time

Let the program run for one minute and read `status.loop_time_max_us`.

| Build | Longest loop | Limit |
| --- | --- | --- |
| Debug | | 10000 µs |
| Release | | 10000 µs |
