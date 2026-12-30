---
layout: chapter
title: Build your first SDL3 window
overline: Foundations
lede: Install SDL3, compile a small C program, and make a window you can interact with.
nav_label: First window
nav_group: Foundations
nav_order: 1
permalink: /chapters/01-first-window/
---

## The goal

By the end of this lab, you will have compiled a real SDL3 application. It opens
a resizable window, draws a colored panel, and changes the panel color when you
click or press Space.

The local checkout has a runnable version in `examples/hello-sdl3/`. The
short examples below show the important ideas here; you do not need to open a
source file in another tab.

## Continue with the five runnable lessons

After trying the colored panel, use `LESSON` to select one small program from
the local checkout:

```sh
make -C examples/lessons -j8 run LESSON=01-window
```

| Lesson | New behavior |
| --- | --- |
| `01-window` | Open and draw in a window |
| `02-move` | Move a square with keyboard input |
| `03-counter` | Change a counter with a click |
| `04-save` | Save and reload a value |
| `05-text` | Accept committed text input |

Change the `LESSON` value to run another step. Each lesson is a complete
program using SDL3's callback entry points; Chapter 2 explains how the
callbacks fit the event loop.

## Install the desktop tools

You need three things:

1. **A C compiler** turns your C source into machine instructions.
2. **GNU Make** reads the build recipe and runs the compiler in the right order.
3. **SDL3 development files** provide the SDL3 headers and libraries used while compiling.

On Fedora, install the tools with:

```sh
sudo dnf install gcc make pkgconf-pkg-config SDL3-devel
```

On macOS, install SDL3 and `pkg-config` with Homebrew. Install GNU Make too if
your computer only has Apple's BSD `make`; the GNU Make command is often named
`gmake` there.

On other Linux distributions, use the package manager to find the SDL3
development package, GNU Make, and `pkg-config` or `pkgconf`. Package names
vary, and an older distribution may not yet offer SDL3. The package needed
here includes headers; installing only an SDL runtime is not enough to compile.

Check whether `pkg-config` can see the SDL3 development package:

```sh
pkg-config --modversion sdl3
```

It should print an SDL3 version. If it says the package cannot be found, check
the development-package installation and the `PKG_CONFIG_PATH` for a
non-standard SDL3 installation before editing the Makefile.

## Build and run the lab

From the repository root, build and run it:

```sh
make -C examples/hello-sdl3 -j8
make -C examples/hello-sdl3 -j8 run
```

You should see a dark window with a large colored panel. Click in the window or
press **Space** to cycle colors. **Escape** or the window's close button quits.
Resize the window and notice that the panel changes size with it.

The build puts the executable in
`examples/hello-sdl3/build/native/hello-sdl3`. Generated files stay separate
from the source.

## How the first window is created

Inside `main()`, first initialize SDL. Then create the window and renderer
together; if creation fails, check SDL's error and release any partially
created handles:

```c
/* Inside main(), after #include <SDL3/SDL.h>. */
if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return 1;
}

SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
if (!SDL_CreateWindowAndRenderer(
        "Hello SDL3", 720, 440,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY,
        &window, &renderer)) {
    SDL_Log("Window setup failed: %s", SDL_GetError());
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
}
```

The complete runnable starter also checks events, draws the colored panel, and
cleans up when the user closes the window. The important calls are:

- `SDL_Init(SDL_INIT_VIDEO)` starts SDL's video system.
- `SDL_CreateWindowAndRenderer(...)` creates a window and a renderer together.
- `SDL_PollEvent(...)` reads queued input and window events; Chapter 2 shows a
  small event-handling example.
- `SDL_RenderClear`, `SDL_RenderFillRect`, and `SDL_RenderPresent` draw and show a frame.
- `SDL_DestroyRenderer`, `SDL_DestroyWindow`, and `SDL_Quit` release resources.

SDL3 functions that can fail generally return a success value. When one fails,
the example prints `SDL_GetError()` while handling that failure. Do not copy an
SDL2 tutorial blindly: SDL3 changed several function signatures, return values,
and event names.

## Two values shape the demo

The click and Space handlers advance this color list:

```c
static const SDL_Color colors[] = {
    { 230, 111,  81, 255 },
    {  42, 157, 143, 255 },
    { 233, 196, 106, 255 },
};
```

The panel uses renderer-output pixels, so it stays centered and proportional
when the window changes size:

```c
const SDL_FRect panel = {
    output_width * 0.2f, output_height * 0.2f,
    output_width * 0.6f, output_height * 0.6f,
};
```

## Try it yourself

1. Change the starting window size from `720 x 440` to `640 x 480`; rebuild and run.
2. Add a fourth `SDL_Color` to the color list.
3. Make the panel cover more or less of the window by changing the `0.2f` and
   `0.6f` proportions.
4. Press and hold Space. Observe why a real app may choose to ignore repeated
   key-down events for actions that should happen once.

For the next chapter, follow what happens between receiving an event and
presenting a new frame.
