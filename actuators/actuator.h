#ifndef ACTUATOR_H
#define ACTUATOR_H

#include <stdio.h>

typedef struct actuator_t {
    void *params;
    void (*activate)(void *params);
    void (*deactivate)(void *params);
    int (*status)(void *params);
} actuator_t;

#endif // ACTUATOR_H
