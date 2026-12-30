---
layout: chapter
title: Make the application portable
overline: Build skills
lede: Keep shared C code simple while accounting for display size, storage, input, and window differences.
nav_label: Portable design
nav_group: Build skills
nav_order: 4
permalink: /chapters/04-portable-design/
---

## Share the application, not every platform detail

Most application logic can be shared: state, rules, menus, and drawing choices.
Toolchain setup, app startup, permissions, and packaging may need platform
specific steps. Keep those differences at clear boundaries instead of
scattering operating-system checks through every C file.

A small project can begin with:

```text
my-app/
  Makefile
  src/
    main.c
    app.c
  assets/
  mk/
    common.mk
    linux.mk
    windows.mk
  build/
```

Do not create all these folders before they solve a problem. The important
habit is to keep source, assets, platform build rules, and generated files
recognizable.

## Screen sizes and pixel density

Do not assume that a window has the same size forever. Handle resize events
such as `SDL_EVENT_WINDOW_RESIZED` and `SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED`,
then update layout and render targets as needed.

On a high-density display, a window may be measured in logical units while the
renderer draws to more pixels. SDL3 provides `SDL_GetRenderOutputSize` for the
renderer output size. For a UI designed around a fixed logical resolution,
look at `SDL_SetRenderLogicalPresentation`; for a game world, you may instead
choose to scale the camera or viewport yourself.

When creating a window that should use a high-density display, SDL3's flag is
`SDL_WINDOW_HIGH_PIXEL_DENSITY`. Do not copy the old SDL2
`SDL_WINDOW_ALLOW_HIGHDPI` spelling into new SDL3 code.

## Files that travel and files that belong to the user

An asset that ships with the game is not the same as a save file. Do not assume
the working directory is the folder containing the executable, or that an
application can write beside its executable.

- Use `SDL_GetBasePath()` to locate files shipped beside the application. Check
  the returned pointer and release it with `SDL_free()`.
- Use `SDL_GetPrefPath(org, app)` for per-user writable data. It creates a
  platform-appropriate preference directory; release the returned pointer
  with `SDL_free()`.
- Keep asset paths and save paths separate. A packaged application may store
  its assets in a read-only bundle.

Browser builds need extra care: the in-memory file system is not automatically
the same thing as permanent browser storage. If users must keep progress,
configure and test the Emscripten file-system persistence flow and offer an
export or backup for important data.

## Input is not one-size-fits-all

The same app may receive a mouse, touch, game controller, hardware keyboard,
on-screen keyboard, or text input method. Make important actions reachable
without a mouse. Keep keyboard shortcuts separate from typed text, and test
text entry with an input method that can compose characters.

Touch can produce mouse-like events as well as SDL touch events. Decide which
event path your UI uses so a single tap does not trigger an action twice.
Test both event types on a real touch device; desktop mouse simulation cannot
prove that the on-screen keyboard or gestures behave correctly.

## Windows, mobile, and browser windows

On desktop, a user may open several windows. Each event includes a window ID;
use it rather than assuming that the main window is always the one being used.
Also handle a window close request separately from the app-wide quit event.

Mobile apps commonly have one full-screen view and can be suspended while
another app is active. A browser app usually has one canvas and can be paused
or throttled when its tab is hidden. Keep the app usable with one window and
save important state at reasonable checkpoints.

Some renderers can lose their graphics resources after a device reset. If the
app handles `SDL_EVENT_RENDER_DEVICE_RESET` or
`SDL_EVENT_RENDER_TARGETS_RESET`, recreate or reload the affected resources;
do not expect a texture handle to remain valid forever.

## Try it yourself

Change the starter app so its panel remains centered and keeps the same
proportions at several window sizes. Then add one persistent setting under
`SDL_GetPrefPath()` and make sure your asset loading does not depend on which
directory the user launched the program from.
