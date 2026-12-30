EMCC ?= emcc
CC = $(EMCC)
ARCH := wasm32
EXE := .html
WEB_PORT ?= 8000

SDL_CFLAGS := --use-port=sdl3
SDL_LIBS := --use-port=sdl3
PLATFORM_LDFLAGS := -sALLOW_MEMORY_GROWTH
RUN_COMMAND = python3 -m http.server $(WEB_PORT) --directory $(BUILD_DIR)
