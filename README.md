# Manfaloty

## Commands:

| Code  | Description                        |
|-------|------------------------------------|
| 1     | Gripper toggle close jaws          |
| -1    | Gripper toggle open jaws           |
| 2     | Gripper pitch up                   |
| -2    | Gripper pitch down                 |
| 3     | Gripper roll right                 |
| -3    | Gripper roll left                  |
| 4     | Camera pitch up                    |
| -4    | Camera pitch down                  |
| 5     | Turn pump on                       |
| -5    | Turn pump off                      |
| 6     | Start pH sensor reading            |
| 100   | Reset motors                       |
| 1000  | Restart ESP                        |


## GPIO mappings:

```
CAMERA_SERVO_PIN 5
PUMP_IN_PIN 17
PH_SENSOR_PIN 0
RIGHT_SERVO_PIN 18
LEFT_SERVO_PIN 19
GRIPPER_PWM_PIN 23
GRIPPER_DIR_PIN 22
GRIPPER_ENCODER_A_PIN 4
GRIPPER_ENCODER_B_PIN 21
```
