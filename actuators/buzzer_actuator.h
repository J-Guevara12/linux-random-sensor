#ifndef BUZZER_ACTUATOR_H
#define BUZZER_ACTUATOR_H

#include "actuator.h"

actuator_t *buzzer_actuator_create();
void buzzer_actuator_destroy(actuator_t *actuator);

#endif // BUZZER_ACTUATOR_H
