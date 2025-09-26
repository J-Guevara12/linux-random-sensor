#include "sensor.h"
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>

static int urandom_fd = -1;

void sensor_init(void) {
    urandom_fd = open("/dev/urandom", O_RDONLY);
    if (urandom_fd == -1) {
        perror("Failed to open /dev/urandom");
        exit(EXIT_FAILURE);
    }
}

double sensor_read(void) {
    if (urandom_fd == -1) {
        fprintf(stderr, "Sensor not initialized. Call sensor_init() first.\n");
        return -1.0;
    }

    unsigned int random_value;
    ssize_t bytes_read = read(urandom_fd, &random_value, sizeof(random_value));

    if (bytes_read < (ssize_t)sizeof(random_value)) {
        fprintf(stderr, "Failed to read from /dev/urandom\n");
        return -1.0;
    }

    return (double)random_value / (double)UINT32_MAX * 100.0;
}
