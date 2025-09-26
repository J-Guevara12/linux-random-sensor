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

### Actuator Module

The actuator module provides a generic interface for controlling actuators. It consists of the following files:

*   `actuators/actuator.h`: Header file for the actuator interface.
*   `actuators/led_actuator.c`: Implementation of the LED actuator.
*   `actuators/led_actuator.h`: Header file for the LED actuator.
*   `actuators/buzzer_actuator.c`: Implementation of the buzzer actuator.
*   `actuators/buzzer_actuator.h`: Header file for the buzzer actuator.

The actuator interface defines a struct with function pointers for activating, deactivating, and getting the status of an actuator. The LED and buzzer actuators are two implementations of this interface.

#### Polymorphism in Actuators

A key feature of this project is the polymorphic design of the actuator module. Polymorphism is achieved through the use of a generic actuator interface defined in `actuators/actuator.h`.

The `actuator_t` struct defines a common interface for all actuators:

```c
typedef struct actuator_t {
    void *params;
    void (*activate)(void *params);
    void (*deactivate)(void *params);
    int (*status)(void *params);
} actuator_t;
```

This interface uses function pointers to allow for different implementations of the `activate`, `deactivate`, and `status` functions. The `led_actuator.c` and `buzzer_actuator.c` files provide concrete implementations of this interface.

The controller, in `controller/ctl.c`, can then use this generic interface to control any type of actuator without needing to know the specific details of its implementation. For example, the controller can activate the LED and the buzzer using the same function call:

```c
// In controller/ctl.c
actuator_t *led = led_actuator_create();
actuator_t *buzzer = buzzer_actuator_create();

// ...

led->activate(led->params);
buzzer->activate(buzzer->params);
```

This design makes the system more modular and extensible. New types of actuators can be added to the system without modifying the controller code, as long as they implement the `actuator_t` interface.

### Controller Module

The controller module is the main part of the project. It consists of the following file:

*   `controller/ctl.c`: The main controller logic.

The controller initializes the sensor and actuators, and then enters an infinite loop where it reads the sensor value every 100ms. If the sensor value is above a certain threshold, it activates the LED and buzzer. If the value is below the threshold, it schedules the deactivation of the buzzer after 1 second and the LED after 5 seconds.

