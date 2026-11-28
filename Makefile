CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
TARGET = addressbook
SOURCES = main.c addressbook.c

.PHONY: all clean run test

all: $(TARGET)

$(TARGET): $(SOURCES) addressbook.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

test:
	./tests/run_tests.sh

clean:
	rm -f $(TARGET) $(TARGET).exe *.o
