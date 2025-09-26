#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include "../sensor/sensor.h"
#include "../actuators/led_actuator.h"
#include "../actuators/buzzer_actuator.h"

#define SENSOR_THRESHOLD 90.0
#define SAMPLE_INTERVAL_MS 100

// Function to get monotonic time in milliseconds
long long get_monotonic_time_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

int main() {
    sensor_init();

    actuator_t *led = led_actuator_create();
    actuator_t *buzzer = buzzer_actuator_create();

    if (!led || !buzzer) {
        fprintf(stderr, "Failed to create actuators\n");
        return 1;
    }

    long long buzzer_deactivation_time = -1;
    long long led_deactivation_time = -1;

    printf("Timestamp (ms), Sensor Value, LED State, Buzzer State\n");

    while (1) {
        long long current_time = get_monotonic_time_ms();

        // Deactivation logic
        if (buzzer_deactivation_time != -1 && current_time >= buzzer_deactivation_time) {
            buzzer->deactivate(buzzer->params);
            buzzer_deactivation_time = -1;
        }
        if (led_deactivation_time != -1 && current_time >= led_deactivation_time) {
            led->deactivate(led->params);
            led_deactivation_time = -1;
        }

        double sensor_value = sensor_read();

        if (sensor_value >= SENSOR_THRESHOLD) {
            led->activate(led->params);
            buzzer->activate(buzzer->params);
            buzzer_deactivation_time = -1; // Cancel deactivation
            led_deactivation_time = -1;    // Cancel deactivation
        } else {
            if (buzzer->status(buzzer->params)) {
                if (buzzer_deactivation_time == -1) {
                    buzzer_deactivation_time = current_time + 1000; // 1 second
                }
            }
            if (led->status(led->params)) {
                if (led_deactivation_time == -1) {
                    led_deactivation_time = current_time + 5000; // 5 seconds
                }
            }
        }

        // Logging
        printf("%lld, %.2f, %d, %d\n",
               current_time,
               sensor_value,
               led->status(led->params),
               buzzer->status(buzzer->params));
        fflush(stdout);

        usleep(SAMPLE_INTERVAL_MS * 1000);
    }

    // Cleanup
    led_actuator_destroy(led);
    buzzer_actuator_destroy(buzzer);
    // It's not necesary to implement a destructor for the sensor as no memory allocation was made

    return 0;
}
