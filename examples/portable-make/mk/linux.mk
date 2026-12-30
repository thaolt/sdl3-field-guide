ifneq ($(shell uname -s),Linux)
$(error PLATFORM=linux uses the Linux host toolchain; select the matching platform)
endif

CC ?= cc
PKG_CONFIG ?= pkg-config
ARCH ?= $(shell uname -m)
RUN_COMMAND = $(TARGET)

include mk/pkg-config-sdl.mk
