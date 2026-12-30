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

The complete source lives in
[`examples/hello-sdl3/src/main.c`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/hello-sdl3/src/main.c).
Its Makefile is
[`examples/hello-sdl3/Makefile`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/hello-sdl3/Makefile).
You do not need to type a large program before seeing your first result.

## Continue with the five runnable lessons

After trying the colored panel, run the small programs in
[`examples/lessons/`]({{ site.source_repository }}/tree/{{ site.source_branch }}/examples/lessons).
Each file is a complete application; `LESSON` selects which one Make builds:

```sh
make -C examples/lessons list
make -C examples/lessons run LESSON=01-window
make -C examples/lessons run LESSON=02-move
make -C examples/lessons run LESSON=03-counter
make -C examples/lessons run LESSON=04-save
make -C examples/lessons run LESSON=05-text
```

The sequence opens a window, moves a square, adds a clickable counter, saves
the count, and accepts text. Lessons 1-5 use SDL3's callback entry points so
you can focus on one new behavior at a time. Chapter 2 explains how those
callbacks fit the SDL event loop.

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

From the repository root, enter the example and build it:

```sh
cd examples/hello-sdl3
make -j8
make run
```

You should see a dark window with a large colored panel. Click in the window or
press **Space** to cycle colors. **Escape** or the window's close button quits.
Resize the window and notice that the panel changes size with it.

The build puts the executable in `build/native/hello-sdl3`. The source stays in
`src/`; generated files do not get mixed in with your C source.

## Read the starter before changing it

Find these pieces in `src/main.c`:

- `SDL_Init(SDL_INIT_VIDEO)` starts SDL's video system.
- `SDL_CreateWindowAndRenderer(...)` creates a window and a renderer together.
- `SDL_PollEvent(...)` reads queued input and window events.
- `SDL_RenderClear`, `SDL_RenderFillRect`, and `SDL_RenderPresent` draw and show a frame.
- `SDL_DestroyRenderer`, `SDL_DestroyWindow`, and `SDL_Quit` release resources.

SDL3 functions that can fail generally return a success value. When one fails,
the example prints `SDL_GetError()` while handling that failure. Do not copy an
SDL2 tutorial blindly: SDL3 changed several function signatures, return values,
and event names.

## Try it yourself

1. Change the starting window size from `720 x 440` to `640 x 480`; rebuild and run.
2. Add a fourth `SDL_Color` to the color list.
3. Make the panel cover more or less of the window by changing the `0.2f` and
   `0.6f` proportions.
4. Press and hold Space. Observe why a real app may choose to ignore repeated
   key-down events for actions that should happen once.

For the next chapter, follow what happens between receiving an event and
presenting a new frame.
