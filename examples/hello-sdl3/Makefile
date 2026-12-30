APP := hello-sdl3
PLATFORM ?= native
BUILD_DIR ?= build/$(PLATFORM)
PKG_CONFIG ?= pkg-config
CC ?= cc

SDL_CFLAGS := $(shell $(PKG_CONFIG) --cflags sdl3)
SDL_LIBS := $(shell $(PKG_CONFIG) --libs sdl3)

CPPFLAGS += $(SDL_CFLAGS)
CFLAGS ?= -O2 -g
CFLAGS += -std=c17 -Wall -Wextra -Wpedantic
LDLIBS += $(SDL_LIBS)

SOURCE := src/main.c
OBJECT := $(BUILD_DIR)/main.o
DEPENDENCY := $(OBJECT:.o=.d)
TARGET := $(BUILD_DIR)/$(APP)$(EXE)

.DEFAULT_GOAL := all
.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJECT)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJECT): $(SOURCE)
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPENDENCY)

run: $(TARGET)
	$(TARGET)

clean:
	$(RM) -r $(BUILD_DIR)
