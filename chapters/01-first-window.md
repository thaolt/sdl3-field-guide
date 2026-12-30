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

## What you will make

You will build **Color Counter**, a small window with a colored panel. Over the
next chapters the panel becomes a button, its color becomes application state,
and the app remembers your choice. The same final C sources are used for the
desktop, Android, iOS and browser builds.

You need basic C functions, structs and pointers. If you are new to SDL or
Make, follow the commands in order. Run them in a terminal.

## Get the files

Clone the guide, then enter its root directory.

```sh
git clone https://github.com/thaolt/sdl3-field-guide.git
cd sdl3-field-guide
```

If you downloaded a ZIP, enter the extracted directory instead. The paths below
are relative to this root. The workshop lives in `examples/workshop/`.

## Install the tools

On Fedora, install the compiler, GNU Make, pkg-config and SDL3 headers and
libraries.

```sh
sudo dnf install gcc make pkgconf-pkg-config SDL3-devel
pkg-config --modversion sdl3
```

On macOS, install Xcode Command Line Tools and use Homebrew for the remaining
tools.

```sh
xcode-select --install
brew install sdl3 pkgconf make
pkg-config --modversion sdl3
```

Use `gmake` in place of `make` if Homebrew installed GNU Make under that
name. On other Linux distributions, install the equivalent SDL3 development
package. Windows setup is in Chapter 6. The workshop targets SDL 3.2 or later.
The commands below work as written on Linux and macOS. On Windows, follow
Chapter 6 and add `PLATFORM=windows ARCH=x86_64 EXE=.exe CC=gcc` to the
workshop Make commands.

The version command should print a number such as `3.4.22`. If it reports
that `sdl3` was not found, check the development package and
`pkg-config --variable=pc_path pkg-config`. For a custom installation, add
the directory containing `sdl3.pc` to `PKG_CONFIG_PATH`.

## Build the first window

```sh
make -C examples/workshop STAGE=01-window
make -C examples/workshop run STAGE=01-window
```

You should see a dark window with an orange rectangle. Close the window or
press Escape to quit. The executable is in
`examples/workshop/build/<platform>/<toolchain>/<architecture>/debug/01-window/color-counter`
(with `.exe` on Windows).

<img src="{{ '/assets/workshop/color-counter.png' | relative_url }}"
     alt="The final workshop window showing the colored button"
     style="display: block; max-width: 100%; height: auto; margin: 0 auto;">

The image shows the final stage rendered with SDL's software renderer.
The first stage places the rectangle at a fixed position. Later stages center it.

## Read the program

SDL calls `SDL_AppInit` once to create the window and renderer. It passes the
allocated `App` pointer to the other callbacks. `SDL_AppEvent` receives
input and close events. `SDL_AppIterate` draws one frame and returns.
`SDL_AppQuit` releases the handles and the allocated state.

The render calls clear the old frame, set a drawing color, fill the rectangle
and present the new frame. A false return from a drawing call is logged so you
can see the error in the terminal.

Inside `SDL_AppInit`, the essential setup is:

```c
if (!SDL_Init(SDL_INIT_VIDEO) ||
    !SDL_CreateWindowAndRenderer("Color Counter", 800, 450,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY,
        &app->window, &app->renderer)) {
    SDL_Log("Startup: %s", SDL_GetError());
    return SDL_APP_FAILURE;
}
```

The complete file includes the app state, callbacks, drawing and cleanup.
{% include workshop/01-window.md %}

## Try it and check your result

1. Change the rectangle width in `01-window/main.c` from 200 to 300.
2. Run the same Make command again. The compiler should run again.
3. Check that the rectangle is wider. Restore the value when you are done.

If `SDL3/SDL.h` is missing, check the development package and
`pkg-config --cflags sdl3`. If the linker reports undefined SDL symbols,
inspect `pkg-config --libs sdl3`. If the program cannot load the shared
library, check the runtime library search path.

**Checkpoint** Can you point to the code that creates the window and the code
that draws the rectangle? Can you rebuild after changing a value?

Continue to Chapter 2 to make the rectangle respond to input.

### Exercise solution

In `01-window/main.c`, change the rectangle to
`SDL_FRect panel = { 100, 100, 300, 100 };`. Rebuild and look for a wider
rectangle. The four values are x, y, width and height.
