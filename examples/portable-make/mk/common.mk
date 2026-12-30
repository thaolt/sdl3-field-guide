ARCH ?= host
BUILD_DIR ?= build/$(PLATFORM)/$(ARCH)/$(CONFIG)
EXE ?=
TARGET ?= $(BUILD_DIR)/$(APP)$(EXE)
SOURCES ?= $(wildcard src/*.c)
OBJECTS := $(patsubst src/%.c,$(BUILD_DIR)/obj/%.o,$(SOURCES))
DEPFILES := $(OBJECTS:.o=.d)

ifeq ($(CONFIG),release)
CFLAGS ?= -O2
else
CFLAGS ?= -O0 -g3
endif
APP_CFLAGS := -std=c17 -Wall -Wextra -Wpedantic
RUN_COMMAND ?= $(TARGET)

.DEFAULT_GOAL := all
.PHONY: all run info clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $(PLATFORM_LDFLAGS) $^ $(LDLIBS) $(SDL_LIBS) -o $@

$(BUILD_DIR)/obj/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) -Isrc $(SDL_CFLAGS) $(CFLAGS) $(APP_CFLAGS) \
		-MMD -MP -MF $(@:.o=.d) -c $< -o $@

-include $(DEPFILES)

run: $(TARGET) $(RUN_PREREQUISITES)
	$(RUN_COMMAND)

ifneq ($(strip $(PACKAGE_COMMAND)),)
.PHONY: package
package: $(TARGET)
	$(PACKAGE_COMMAND)
endif

info:
	@printf 'Platform:     %s\n' '$(PLATFORM)'
	@printf 'Architecture: %s\n' '$(ARCH)'
	@printf 'Configuration: %s\n' '$(CONFIG)'
	@printf 'Compiler:     %s\n' '$(CC)'
	@printf 'Build dir:    %s\n' '$(BUILD_DIR)'
	@printf 'Output:       %s\n' '$(TARGET)'
	@printf 'CPPFLAGS:     %s\n' '$(CPPFLAGS)'
	@printf 'CFLAGS:       %s\n' '$(CFLAGS)'
	@printf 'SDL_CFLAGS:   %s\n' '$(SDL_CFLAGS)'
	@printf 'LDFLAGS:      %s\n' '$(LDFLAGS)'
	@printf 'PLATFORM_LDFLAGS: %s\n' '$(PLATFORM_LDFLAGS)'
	@printf 'LDLIBS:       %s\n' '$(LDLIBS)'
	@printf 'SDL_LIBS:     %s\n' '$(SDL_LIBS)'

clean:
	$(RM) -r $(BUILD_DIR)
