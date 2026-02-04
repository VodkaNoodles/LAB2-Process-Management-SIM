#define c compiler to use
CC=gcc

#define compile-time flags
CFLAGS =-Wall -g

#define exe name
TARGET=PMSim

#target will be rebuilt when 'make' is run
$(TARGET): $(TARGET).c
	$(CC) $(CFLAGS) -o $(TARGET) $(TARGET).c


