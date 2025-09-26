#ifndef LED_ACTUATOR_H
#define LED_ACTUATOR_H

#include "actuator.h"

actuator_t *led_actuator_create();
void led_actuator_destroy(actuator_t *actuator);

#endif // LED_ACTUATOR_H
