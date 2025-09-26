# Closed-Loop Controller

This project implements a simple closed-loop controller in C. The controller reads data from a sensor and, based on the values, controls two actuators: an LED and a buzzer. This project is designed to demonstrate modular programming, the use of headers and interfaces, and the basics of the compilation and linking process in C.

## File Structure

```
.
├── actuators
│   ├── actuator.h
│   ├── buzzer_actuator.c
│   ├── buzzer_actuator.h
│   ├── led_actuator.c
│   └── led_actuator.h
├── assignment.md
├── controller
│   └── ctl.c
├── ctl64_output.txt
├── Makefile
├── README.md
└── sensor
    ├── sensor.c
    └── sensor.h
```

## Modules

### Sensor Module

The sensor module is responsible for providing sensor readings. It consists of the following files:

*   `sensor/sensor.h`: Header file for the sensor module.
*   `sensor/sensor.c`: Implementation of the sensor module.

The sensor module provides the following functions:

*   `void sensor_init(void)`: Initializes the sensor. This function must be called before any other sensor function.
*   `double sensor_read(void)`: Reads the sensor and returns the current value.

The current implementation of the sensor module uses `/dev/urandom` to generate random values between 0 and 100.
