CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I/opt/homebrew/opt/gdbm/include
LDFLAGS = -L/opt/homebrew/lib -lgdbm
TARGET = calender
SOURCES = main.c calender_systems.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

%.o: %.c calender_systems.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

test: $(TARGET)
	./$(TARGET)

.PHONY: all clean test
