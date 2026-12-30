LESSON ?= 01-window
LESSONS := 01-window 02-move 03-counter 04-save 05-text
PLATFORM ?= native
BUILD_DIR ?= build/$(PLATFORM)
WEB_DIR ?= build/web
PKG_CONFIG ?= pkg-config
CC ?= cc
EMCC ?= emcc

ifeq ($(filter $(LESSON),$(LESSONS)),)
$(error Unknown LESSON='$(LESSON)'; choose one of: $(LESSONS))
endif

SOURCE := src/$(LESSON).c
OBJECT := $(BUILD_DIR)/$(LESSON).o
DEPENDENCY := $(OBJECT:.o=.d)
TARGET := $(BUILD_DIR)/$(LESSON)$(EXE)
WEB_TARGET := $(WEB_DIR)/$(LESSON).html

SDL_CFLAGS := $(shell $(PKG_CONFIG) --cflags sdl3 2>/dev/null)
SDL_LIBS := $(shell $(PKG_CONFIG) --libs sdl3 2>/dev/null)

CPPFLAGS += $(SDL_CFLAGS)
CFLAGS ?= -O2 -g
CFLAGS += -std=c17 -Wall -Wextra -Wpedantic
LDLIBS += $(SDL_LIBS)

.DEFAULT_GOAL := all
.PHONY: all run list web clean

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

list:
	@printf '%s\n' $(LESSONS)

$(WEB_TARGET): $(SOURCE)
	@mkdir -p $(@D)
	$(EMCC) $(CFLAGS) --use-port=sdl3 -sALLOW_MEMORY_GROWTH $< -o $@

web: $(WEB_TARGET)

clean:
	$(RM) -r build
