CC = gcc
CFLAGS = -Wall -Wextra -O2 $(shell pkg-config --cflags ncurses)
LIBS = $(shell pkg-config --libs ncurses)
TARGET = minimal-tui

SRCDIR = src
OBJDIR = build
BINDIR = bin

SOURCES = $(SRCDIR)/main.c
OBJECTS = $(OBJDIR)/main.o
EXECUTABLE = $(BINDIR)/$(TARGET)

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	@mkdir -p $(BINDIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)
	@echo "✅ Build complete: $@"

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR) $(BINDIR)
	@echo "🧹 Clean complete"

run: $(EXECUTABLE)
	./$(EXECUTABLE)

install: $(EXECUTABLE)
	install -Dm755 $(EXECUTABLE) /usr/local/bin/$(TARGET)

.PHONY: all clean run install

