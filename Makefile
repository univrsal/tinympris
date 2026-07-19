CC       ?= cc
CFLAGS   ?= -std=c11 -Wall -Wextra -Wpedantic -O2
PKG      := dbus-1

CFLAGS   += $(shell pkg-config --cflags $(PKG))
LDLIBS   := $(shell pkg-config --libs $(PKG))

TARGET   := tinympris_demo
SRC      := tinympris_demo.c

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC) tinympris.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
