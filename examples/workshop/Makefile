STAGE ?= 05-layout
STAGES := 01-window 02-button 03-model 04-save 05-layout
ifeq ($(filter $(STAGE),$(STAGES)),)
$(error Unknown STAGE '$(STAGE)'; choose one of $(STAGES))
endif

CC ?= cc
PKG_CONFIG ?= pkg-config
EMCC ?= emcc
EXE ?=
TOOLCHAIN ?= $(notdir $(lastword $(CC)))

HOST_OS := $(shell uname -s 2>/dev/null)
ifeq ($(HOST_OS),Linux)
HOST_PLATFORM := linux
else ifeq ($(HOST_OS),Darwin)
HOST_PLATFORM := macos
else ifneq (,$(filter MINGW% MSYS% CYGWIN%,$(HOST_OS)))
HOST_PLATFORM := windows
else
HOST_PLATFORM := native
endif

PLATFORM ?= $(HOST_PLATFORM)
ARCH ?= $(shell uname -m)
CONFIG ?= debug
ifeq ($(CONFIG),debug)
CFLAGS ?= -O0 -g
else ifeq ($(CONFIG),release)
CFLAGS ?= -O2 -DNDEBUG
else
$(error Unknown CONFIG '$(CONFIG)'; choose debug or release)
endif

BUILD_DIR ?= build/$(PLATFORM)/$(TOOLCHAIN)/$(ARCH)/$(CONFIG)/$(STAGE)
SOURCES := $(wildcard $(STAGE)/*.c)
OBJECTS := $(patsubst $(STAGE)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))
SDL_CFLAGS = $(shell $(PKG_CONFIG) --cflags sdl3)
SDL_LIBS = $(shell $(PKG_CONFIG) --libs sdl3)
WARNINGS := -std=c17 -Wall -Wextra -Wpedantic

.DEFAULT_GOAL := all
.PHONY: all run clean web test android-package android-install

all: $(BUILD_DIR)/color-counter$(EXE)

$(BUILD_DIR)/color-counter$(EXE): $(OBJECTS)
	$(CC) $(LDFLAGS) $^ $(SDL_LIBS) $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: $(STAGE)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(SDL_CFLAGS) $(CFLAGS) $(WARNINGS) -MMD -MP -c $< -o $@

-include $(OBJECTS:.o=.d)

run: all
	$(BUILD_DIR)/color-counter$(EXE)

# Web and mobile use the final lesson's shared sources.
web:
	@mkdir -p build/web
	$(EMCC) -std=c17 -I05-layout --use-port=sdl3 -sALLOW_MEMORY_GROWTH \
		05-layout/*.c -o build/web/color-counter.html

SDL_SOURCE ?=
ANDROID_OUT := $(CURDIR)/build/android-generated
android-package:
	@test -n "$(SDL_SOURCE)" || { echo "Set SDL_SOURCE to the SDL 3.4.22 source checkout"; exit 1; }
	python3 tools/prepare-android.py "$(SDL_SOURCE)" "$(ANDROID_OUT)"
	cd "$(ANDROID_OUT)/org.example.colorcounter" && ./gradlew assembleDebug

android-install: android-package
	cd "$(ANDROID_OUT)/org.example.colorcounter" && ./gradlew installDebug

MODEL_DIR := $(if $(filter 03-model 04-save 05-layout,$(STAGE)),$(STAGE),05-layout)
test:
	@mkdir -p build/tests
	$(CC) -std=c17 -Wall -Wextra -Wpedantic -I$(MODEL_DIR) \
		tests/test_model.c $(MODEL_DIR)/model.c -o build/tests/test-model
	build/tests/test-model

clean:
	$(RM) -r build

.PHONY: ios-simulator ios-device
IOS_PROJECT := platform/ios/ColorCounter.xcodeproj
IOS_FRAMEWORK := platform/ios/SDL3.xcframework

ios-simulator:
	@test -d "$(IOS_FRAMEWORK)" || { echo "Add SDL3.xcframework to platform/ios first"; exit 1; }
	xcodebuild -project "$(IOS_PROJECT)" -target ColorCounter -configuration Debug \
		-sdk iphonesimulator CODE_SIGNING_ALLOWED=NO SYMROOT="$(CURDIR)/build/ios-simulator" \
		OBJROOT="$(CURDIR)/build/ios-simulator/obj" build

ios-device:
	@test -d "$(IOS_FRAMEWORK)" || { echo "Add SDL3.xcframework to platform/ios first"; exit 1; }
	xcodebuild -project "$(IOS_PROJECT)" -target ColorCounter -configuration Debug \
		-sdk iphoneos -allowProvisioningUpdates SYMROOT="$(CURDIR)/build/ios-device" \
		OBJROOT="$(CURDIR)/build/ios-device/obj" build

# Linux headless smoke test. Use an isolated home for the settings file.
.PHONY: test-ui
test-ui:
	@mkdir -p build/tests
	$(CC) -std=c17 -Wall -Wextra -Wpedantic $(SDL_CFLAGS) \
		tests/test_app.c 05-layout/model.c 05-layout/storage.c $(SDL_LIBS) \
		-o build/tests/test-app
	@home=$$(mktemp -d); trap 'rm -rf "$$home"' EXIT; \
		HOME="$$home" XDG_DATA_HOME="$$home/data" SDL_VIDEODRIVER=dummy \
		build/tests/test-app
