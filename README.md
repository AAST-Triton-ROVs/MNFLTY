![Banner](./.github/banner.png)

## Commands:

| Code | Description             |
| ---- | ----------------------- |
| 1    | Gripper close jaws      |
| -1   | Gripper open jaws       |
| 2    | Turn pump on            |
| -2   | Turn pump off           |
| 3    | Turn led on             |
| -3   | Turn led off            |
| 4    | Start pH sensor reading |
| 100  | Reset motors            |
| 1000 | Reset arduino           |

## GPIO mappings:

| Function         | Pin Number |
| ---------------- | ---------- |
| JAW_SERVO_PIN    | D6         |
| LED_CONTROL_PIN  | D9         |
| PUMP_CONTROL_PIN | D8         |
| PH_SENSOR_PIN    | A0         |
