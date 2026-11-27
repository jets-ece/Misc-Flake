CC = gcc
CFLAGS = `pkg-config --cflags gtk+-3.0` -Wall -Wextra
LIBS = `pkg-config --libs gtk+-3.0` -lm
TARGET = about-linux

all: $(TARGET)

$(TARGET): about-linux.c
	$(CC) $(CFLAGS) -o $(TARGET) about-linux.c $(LIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean

