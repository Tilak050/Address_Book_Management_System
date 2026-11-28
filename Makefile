CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
TARGET = addressbook
SOURCES = main.c addressbook.c

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SOURCES) addressbook.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o
