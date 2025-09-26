#include "led_actuator.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int is_active;
} led_params_t;

void led_activate(void *params) {
    led_params_t *p = (led_params_t *)params;
    p->is_active = 1;
    printf("LED: Activated\n");
}

void led_deactivate(void *params) {
    led_params_t *p = (led_params_t *)params;
    p->is_active = 0;
    printf("LED: Deactivated\n");
}

int led_status(void *params) {
    led_params_t *p = (led_params_t *)params;
    return p->is_active;
}

actuator_t *led_actuator_create() {
    actuator_t *actuator = (actuator_t *)malloc(sizeof(actuator_t));
    if (!actuator) {
        return NULL;
    }

    led_params_t *params = (led_params_t *)malloc(sizeof(led_params_t));
    if (!params) {
        free(actuator);
        return NULL;
    }
    params->is_active = 0;

    actuator->params = params;
    actuator->activate = led_activate;
    actuator->deactivate = led_deactivate;
    actuator->status = led_status;

    return actuator;
}

void led_actuator_destroy(actuator_t *actuator) {
    if (actuator) {
        free(actuator->params);
        free(actuator);
    }
}
