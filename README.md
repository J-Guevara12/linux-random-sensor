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

## Build Instructions

To build the project, you can use the provided `Makefile`. The following commands are available:

*   `make ctl64`: Compiles the project and creates the `ctl64` executable.
*   `make ctl32`: Compiles the project and creates the `ctl32` executable.
*   `make clean`: Removes the compiled files.

## Execution Logs

```
TIMESTAMP (MS), SENSOR VALUE, LED STATE, BUZZER STATE
23854830, 61.16, 0, 0
23854935, 46.08, 0, 0
23855041, 53.60, 0, 0
23855142, 17.66, 0, 0
23855244, 67.07, 0, 0
23855347, 39.52, 0, 0
23855450, 55.72, 0, 0
23855552, 83.30, 0, 0
23855653, 1.97, 0, 0
23855757, 81.97, 0, 0
23855859, 55.72, 0, 0
23855961, 58.35, 0, 0
23856062, 73.21, 0, 0
23856165, 3.29, 0, 0
23856266, 84.99, 0, 0
23856370, 50.84, 0, 0
23856470, 87.32, 0, 0
23856626, 1.75, 0, 0
23856778, 84.14, 0, 0
LED: ACTIVATED
BUZZER: ACTIVATED
23856879, 91.01, 1, 1
23857017, 7.68, 1, 1
LED: ACTIVATED
BUZZER: ACTIVATED
23857121, 97.58, 1, 1
23857260, 72.04, 1, 1
23857366, 88.56, 1, 1
23857508, 87.80, 1, 1
23857609, 61.29, 1, 1
23857793, 45.47, 1, 1
```

FOR A MORE DETAILED LOG, PLEASE REFER TO THE `EXECUTION.LOG` FILE.

## MODULES

### SENSOR MODULE

THE SENSOR MODULE IS RESPONSIBLE FOR PROVIDING SENSOR READINGS. IT CONSISTS OF THE FOLLOWING FILES:

*   `SENSOR/SENSOR.H`: HEADER FILE FOR THE SENSOR MODULE.
*   `SENSOR/SENSOR.C`: IMPLEMENTATION OF THE SENSOR MODULE.

THE SENSOR MODULE PROVIDES THE FOLLOWING FUNCTIONS:

*   `VOID SENSOR_INIT(VOID)`: INITIALIZES THE SENSOR. THIS FUNCTION MUST BE CALLED BEFORE ANY OTHER SENSOR FUNCTION.
*   `DOUBLE SENSOR_READ(VOID)`: READS THE SENSOR AND RETURNS THE CURRENT VALUE.

THE CURRENT IMPLEMENTATION OF THE SENSOR MODULE USES `/DEV/URANDOM` TO GENERATE RANDOM VALUES BETWEEN 0 AND 100.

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

## Binary Inspection

### `file` command
```
$ file ctl64 ctl32
ctl64: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=f092854276965bdb5d0281b0d450b5117ffc2201, for GNU/Linux 4.4.0, not stripped
ctl32: ELF 32-bit LSB pie executable, Intel i386, version 1 (SYSV), dynamically linked, interpreter /lib/ld-linux.so.2, BuildID[sha1]=9e1d30e565ab80590545ac3e0979faaac5cde60c, for GNU/Linux 4.4.0, not stripped
```

### `readelf` command

#### ctl64
```
$ readelf -h ctl64
ELF Header:
  Magic:   7f 45 4c 46 02 01 01 00 00 00 00 00 00 00 00 00 
  Class:                             ELF64
  Data:                              2's complement, little endian
  Version:                           1 (current)
  OS/ABI:                            UNIX - System V
  ABI Version:                       0
  Type:                              DYN (Position-Independent Executable file)
  Machine:                           Advanced Micro Devices X86-64
  Version:                           0x1
  Entry point address:               0x1100
  Start of program headers:          64 (bytes into file)
  Start of section headers:          14872 (bytes into file)
  Flags:                             0x0
  Size of this header:               64 (bytes)
  Size of program headers:           56 (bytes)
  Number of program headers:         14
  Size of section headers:           64 (bytes)
  Number of section headers:         30
  Section header string table index: 29
```

#### ctl32
```
$ readelf -h ctl32
ELF Header:
  Magic:   7f 45 4c 46 01 01 01 00 00 00 00 00 00 00 00 00 
  Class:                             ELF32
  Data:                              2's complement, little endian
  Version:                           1 (current)
  OS/ABI:                            UNIX - System V
  ABI Version:                       0
  Type:                              DYN (Position-Independent Executable file)
  Machine:                           Intel 80386
  Version:                           0x1
  Entry point address:               0x1100
  Start of program headers:          52 (bytes into file)
  Start of section headers:          14520 (bytes into file)
  Flags:                             0x0
  Size of this header:               52 (bytes)
  Size of program headers:           32 (bytes)
  Number of program headers:         13
  Size of section headers:           40 (bytes)
  Number of section headers:         30
  Section header string table index: 29
```


The outputs from `file` and `readelf -h` highlight the key differences between the 32-bit and 64-bit executables compiled from the same source code.

- **Architecture:** The `file` command clearly identifies `ctl64` as an `ELF 64-bit LSB pie executable, x86-64` and `ctl32` as an `ELF 32-bit LSB pie executable, Intel i386`. This confirms the Makefile successfully produced binaries for two different target architectures.

- **ELF Header:** The `readelf -h` output provides a more detailed view. The `Class` field shows `ELF64` for `ctl64` and `ELF32` for `ctl32`. Correspondingly, the `Machine` field specifies `Advanced Micro Devices X86-64` for the 64-bit version and `Intel 80386` for the 32-bit one.

- **Dynamic Linking:** Both binaries are dynamically linked, but they use different interpreters as shown by the `file` command. `ctl64` uses `/lib64/ld-linux-x86-64.so.2`, the standard 64-bit dynamic linker, while `ctl32` uses `/lib/ld-linux.so.2`, the 32-bit equivalent. This is crucial for the operating system to load the correct shared libraries (like `libc`) for the respective architecture at runtime.

- **Position-Independent Executable (PIE):** Both executables are compiled as PIE (`Type: DYN`). This is a security feature that allows for Address Space Layout Randomization (ASLR), making it harder to predict memory addresses and exploit vulnerabilities. This is a common default in modern compilers.

## Final reflections:
* **Compile errors:** Compile errors are related with any kind of error that can be detected via static code analysis tools (syntax errors, type errors, missuse of interfaces or functions, undeclared variables).
* **Linker errors:** When each unit of code is compiled (translated to machine code), the *linker* combines them on a single executable, resolving memory addresses for  the functions calls, differences between files and links to external libraries (`stdlib`,...) even if the code has no syntax error the linker will check that all declared and used functions have their corresponding definiction, same as global and static libraries.
* The fact that the code compiled and linked, giving you an executable file does not mean that it's error free, there's a vast spectrum of potential errors (OS incompatible, missing libraries in the host, memory leaks, race conditions, interfering proceses), aknowledging this enables the programmer to think ahead of time, delivering a more refined code.
* **Wrappers:** A wrapper allows to define a common interface for a wide variety of applications that may use the code being developed, enabling collaboration between teams of developers and a more complex structure for a system, where each developer unit instead of worrying about the internals of an implementation can focus on how to interconnect independent components and allowing for a higher level perspective, even though it seems like a OOP aproximation, a wrappers allow to define an interface without combining data with behavior, and also avoiding patterns like inheritance that without a propper approach can make assumptions over code that are not true and may leave an error prone system.
