CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -D_DEFAULT_SOURCE
LDFLAGS = -lrt

# 64-bit build
CTL64_TARGET = ctl64
CTL64_OBJS = controller/ctl.o sensor/sensor.o actuators/led_actuator.o actuators/buzzer_actuator.o

# 32-bit build
CTL32_TARGET = ctl32
CTL32_OBJS = controller/ctl32.o sensor/sensor32.o actuators/led_actuator32.o actuators/buzzer_actuator32.o
CFLAGS32 = -m32

.PHONY: all clean ctl64 ctl32

all: ctl64

ctl64: $(CTL64_OBJS)
	$(CC) $(CFLAGS) -o $(CTL64_TARGET) $(CTL64_OBJS) $(LDFLAGS)

ctl32: $(CTL32_OBJS)
	$(CC) $(CFLAGS) $(CFLAGS32) -o $(CTL32_TARGET) $(CTL32_OBJS) $(LDFLAGS)

# Pattern rule for 64-bit objects
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Pattern rule for 32-bit objects (with different extension)
%32.o: %.c
	$(CC) $(CFLAGS) $(CFLAGS32) -c $< -o $@

clean:
	rm -f $(CTL64_TARGET) $(CTL32_TARGET) $(CTL64_OBJS) $(CTL32_OBJS)
