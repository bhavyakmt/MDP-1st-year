# MORPH-X serial protocol v0

Commands are ASCII, one command per line, terminated with `\n`, at 115200 baud.

| Command | Purpose | Expected response |
| --- | --- | --- |
| `PING` | Check connection | `OK PONG` |
| `STATUS` | Read mode and output state | `STATUS ...` |
| `MODE COMPACT` | Select a named mode | `OK MODE COMPACT` |
| `MODE SNAKE` | Select a named mode | `OK MODE SNAKE` |
| `MODE WIDE` | Select a named mode | `OK MODE WIDE` |
| `MODE MANIPULATION` | Select a named mode | `OK MODE MANIPULATION` |
| `DRIVE <left> <right>` | Set wheel speeds from -255 to 255 | `OK DRIVE` or `ERR ...` |
| `SERVO <degrees>` | Request servo position | `OK SERVO` or `ERR ...` |
| `STOP` | Stop both motors | `OK STOP` |

The mode command records operator selection; it does not imply that the robot
can morph autonomously. Motor and servo output stays disabled until actual
hardware and calibrated positions are entered in `firmware/morphx_config.h`.
