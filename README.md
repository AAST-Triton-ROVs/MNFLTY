![Banner](./.github/banner.png)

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
| 1000  | Restart arduino                    |


## GPIO mappings:

```
CAMERA_SERVO_PIN        D11
RIGHT_SERVO_PIN         D10
LEFT_SERVO_PIN          D9
PUMP_IN_PIN             D8
GRIPPER_PWM_PIN         D6
GRIPPER_DIR_PIN         D5
GRIPPER_ENCODER_A_PIN   D4
GRIPPER_ENCODER_B_PIN   D3
PH_SENSOR_PIN           A0
RESET_CONTROL_PIN       D2 -> RESET
```

** Note: the RESET pin should be connected with a pull up resistor (10k ohms) **

![arduino nano pinouts](.github/images/arduino-nano-pinout.png)
