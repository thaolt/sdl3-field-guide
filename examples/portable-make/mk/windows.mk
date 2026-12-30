ifeq ($(origin CC),default)
CC := x86_64-w64-mingw32-gcc
endif
PKG_CONFIG ?= x86_64-w64-mingw32-pkg-config
ARCH ?= x86_64
EXE := .exe

ifeq ($(OS),Windows_NT)
RUNNER ?=
else
RUNNER ?= wine
endif
RUN_COMMAND = $(RUNNER) $(TARGET)
SDL_PREFIX := $(shell $(PKG_CONFIG) --variable=prefix sdl3 2>/dev/null)
SDL_DLL ?= $(SDL_PREFIX)/bin/SDL3.dll
PACKAGE_COMMAND = cp "$(SDL_DLL)" "$(BUILD_DIR)/"
RUN_PREREQUISITES = package

include mk/pkg-config-sdl.mk
