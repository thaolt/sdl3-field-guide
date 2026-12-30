ifneq ($(shell uname -s),Darwin)
$(error PLATFORM=macos requires macOS and Apple's host SDL3 package)
endif

ifeq ($(origin CC),default)
CC := clang
endif
PKG_CONFIG ?= pkg-config
ARCH ?= $(shell uname -m)
RUN_COMMAND = $(TARGET)

include mk/pkg-config-sdl.mk
