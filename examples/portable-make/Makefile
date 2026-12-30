PLATFORM ?= linux
PLATFORMS := linux macos windows web

ifeq ($(filter $(PLATFORM),$(PLATFORMS)),)
$(error Unknown PLATFORM='$(PLATFORM)'; choose one of: $(PLATFORMS))
endif

APP := portable-demo
CONFIG ?= debug
CONFIGS := debug release

ifeq ($(filter $(CONFIG),$(CONFIGS)),)
$(error Unknown CONFIG='$(CONFIG)'; choose one of: $(CONFIGS))
endif

include mk/$(PLATFORM).mk
include mk/common.mk
