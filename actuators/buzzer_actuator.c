#include "buzzer_actuator.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int is_active;
} buzzer_params_t;

void buzzer_activate(void *params) {
    buzzer_params_t *p = (buzzer_params_t *)params;
    p->is_active = 1;
    printf("BUZZER: Activated\n");
}

void buzzer_deactivate(void *params) {
    buzzer_params_t *p = (buzzer_params_t *)params;
    p->is_active = 0;
    printf("BUZZER: Deactivated\n");
}

int buzzer_status(void *params) {
    buzzer_params_t *p = (buzzer_params_t *)params;
    return p->is_active;
}

actuator_t *buzzer_actuator_create() {
    actuator_t *actuator = (actuator_t *)malloc(sizeof(actuator_t));
    if (!actuator) {
        return NULL;
    }

    buzzer_params_t *params = (buzzer_params_t *)malloc(sizeof(buzzer_params_t));
    if (!params) {
        free(actuator);
        return NULL;
    }
    params->is_active = 0;

    actuator->params = params;
    actuator->activate = buzzer_activate;
    actuator->deactivate = buzzer_deactivate;
    actuator->status = buzzer_status;

    return actuator;
}

void buzzer_actuator_destroy(actuator_t *actuator) {
    if (actuator) {
        free(actuator->params);
        free(actuator);
    }
}
