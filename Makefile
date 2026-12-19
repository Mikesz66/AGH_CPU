CC := gcc
CFLAGS := -Wall -Wextra -std=c11
TARGET ?= sap

SRCS := $(wildcard *.c)

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $^ -o $@

clean:
	rm -f $(TARGET)
