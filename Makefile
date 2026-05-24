CC ?= gcc
TARGET := base_converter
SRC := main.c converter.c history.c

CFLAGS ?= -std=c99 -Wall -Wextra -O2

ifeq ($(OS),Windows_NT)
TARGET := base_converter.exe
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC)

run: all
	./$(TARGET)

clean:
	rm -f base_converter base_converter.exe *.o
