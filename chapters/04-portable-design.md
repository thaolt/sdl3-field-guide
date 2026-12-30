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

## Separate the rules from the window

Run the third stage.

```sh
make -C examples/workshop run STAGE=03-model
make -C examples/workshop test STAGE=03-model
```

The appearance is unchanged. In this stage, `model.h` declares the counter
and `model.c` implements its next-color rule. The test calls that rule without
opening a window. Change the rule temporarily and run the test to see a failure.

The model is an ordinary C function; it does not need SDL:

```c
void counter_next(Counter *counter)
{
    counter->color_index = (counter->color_index + 1u) % COLOR_COUNT;
}
```

Optional source files: [`main.c`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/03-model/main.c),
[`model.c`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/03-model/model.c),
[`model.h`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/03-model/model.h).

## Remember the selected color

The fourth stage adds a small settings file under the user-specific directory
returned by `SDL_GetPrefPath`.

```sh
make -C examples/workshop run STAGE=04-save
```

Click once, close the window and run it again. The selected color should
remain. A missing or invalid file starts the app at color 0. The path returned
by `SDL_GetPrefPath` is allocated and must be released with `SDL_free`.
The app logs a save failure to the terminal.

Inside `settings_save`, the write and cleanup are:

```c
bool ok = SDL_SaveFile(path, &value, 1);
SDL_free(path);
return ok;
```

Optional source files: [`main.c`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/04-save/main.c),
[`model.c`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/04-save/model.c),
[`model.h`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/04-save/model.h),
[`storage.c`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/04-save/storage.c),
[`storage.h`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/04-save/storage.h).

## Resize and touch the button

```sh
make -C examples/workshop run STAGE=05-layout
```

Resize the window. `button_rect` calculates the rectangle from the drawable
size. Both drawing and hit testing call that function. Pointer events are
converted to renderer coordinates before the hit test. The final stage also
handles touch events and ignores mouse events synthesized from touch.

The small label uses SDL's debug text for teaching. A production UI needs
proper font rendering and accessible controls. Pixel-relative sizing here is
a simple demonstration. Real layouts should also account for display scale,
safe areas and minimum touch target sizes.

The button rectangle is calculated in renderer-output coordinates:

```c
int width, height;
if (!SDL_GetRenderOutputSize(app->renderer, &width, &height)) return false;
float w = width * 0.6f;
float h = height * 0.3f;
*rect = (SDL_FRect){ (width - w) / 2.0f, (height - h) / 2.0f, w, h };
```

Optional source files: [`main.c`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/05-layout/main.c),
[`model.c`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/05-layout/model.c),
[`model.h`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/05-layout/model.h),
[`storage.c`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/05-layout/storage.c),
[`storage.h`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/workshop/05-layout/storage.h).

## Exercise

Change the button width from 60% to 40% in `button_rect`. Rebuild and check
that clicking outside the new boundary does nothing. Close and reopen the
app to check the saved color.

**Checkpoint** Which data survives a renderer recreation? Why must the
pointer and the rectangle use the same coordinate space?

### Exercise and checkpoint answers

Set `float w = width * 0.4f;` in the final stage. The button becomes narrower
and the hit test follows it because both use `button_rect`. The counter is
application state. It can survive a renderer recreation if you retain it while
rebuilding the renderer's resources.

## Further portability reference

The following notes cover display scale, files, input and platform lifecycle.

### Share the application, not every platform detail

Most application logic can be shared: state, rules, menus, and drawing choices.
Toolchain setup, app startup, permissions, and packaging may need platform
specific steps. Keep those differences at clear boundaries instead of
scattering operating-system checks through every C file.

A small project can begin with:

```text
examples/portable-make/
  Makefile                  choose the platform
  mk/                       shared rules and platform settings
  src/                      shared C application
  build/<platform>/<arch>/<configuration>/
```

In the local checkout, `examples/portable-make/` is a working version of this
layout. Keep platform settings in `mk/`, application code in `src/`, and
generated files under `build/`; students can follow the Make fragments in the
previous chapter without opening them in a separate browser tab.

Do not create more folders before they solve a problem. The important habit is
to keep source, platform build rules, and generated files recognizable. The
example keeps every output under a platform/architecture/configuration path,
so a Windows object can never be mistaken for a Linux object.

The shared Make rules express that separation with two variables:

```make
BUILD_DIR ?= build/$(PLATFORM)/$(ARCH)/$(CONFIG)
TARGET ?= $(BUILD_DIR)/$(APP)$(EXE)
```

For example, a Linux debug build and a Windows release build get different
object folders as well as different executable names.

The shared Makefile gives every platform the same `all` and `run` actions,
then compiles each source file into that selected folder:

```make
.PHONY: all run
all: $(TARGET)
run: $(TARGET) $(RUN_PREREQUISITES)
	$(RUN_COMMAND)

$(BUILD_DIR)/obj/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) -Isrc $(SDL_CFLAGS) $(CFLAGS) $(APP_CFLAGS) \
	    -MMD -MP -MF $(@:.o=.d) -c $< -o $@
```

`%` matches the source-file name, so `src/menu.c` becomes
`build/<platform>/<arch>/<configuration>/obj/menu.o`. The platform fragment
supplies `CC` and the SDL3 flags; this shared recipe does not need to know
which operating system it is building for.

Put related data in one application-state structure instead of starting with
many unrelated globals. Keep model values (such as a counter or open document)
separate from SDL handles (window, renderer, textures). If the renderer is
recreated after a device reset, the application data should survive even
though textures must be rebuilt.

Keep rendering on the main thread. A worker can load or decode a file, then
hand immutable results to the main thread through a queue. Define who owns and
frees each result if the user closes the view before the work finishes.

```c
#include <stdbool.h>
#include <SDL3/SDL.h>

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    int counter;       /* application data */
    bool dirty;
} App;
```

As the program grows, move model operations into ordinary C functions that do
not need a window; those functions can be tested without starting SDL.
The local Make example keeps its color-cycle rule in plain C, separate from
the SDL calls that draw the result. Chapter 10 shows an optional one-command
check of this separation.

### Screen sizes and pixel density

Do not assume that a window has the same size forever. Handle resize events
such as `SDL_EVENT_WINDOW_RESIZED`, `SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED`, and
`SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED`, then update layout, text metrics, and
render targets as needed.

Three measurements describe different things:

1. **Window size** is the OS-facing size, queried with `SDL_GetWindowSize`.
2. **Renderer output size** is the drawable pixel size, queried with
   `SDL_GetRenderOutputSize`.
3. **Display scale** describes how large the user expects content to appear,
   queried per window with `SDL_GetWindowDisplayScale`.

`SDL_GetWindowPixelDensity` is useful when reasoning about window pixels versus
drawable pixels. Do not multiply every scale value together blindly; query the
values and choose one coordinate system for layout and hit-testing.

```c
int window_w, window_h, output_w, output_h;
SDL_GetWindowSize(window, &window_w, &window_h);
SDL_GetRenderOutputSize(renderer, &output_w, &output_h);
float density = SDL_GetWindowPixelDensity(window);
float display_scale = SDL_GetWindowDisplayScale(window);
SDL_Log("window %dx%d, output %dx%d, pixel density %.2f, display scale %.2f",
        window_w, window_h, output_w, output_h, density, display_scale);
```

For example, a window can report `800 x 450` while its renderer output is
`1600 x 900`: the drawable has twice as many pixels in each direction. That
does not mean the UI should automatically become twice as large. With a
logical canvas of `800 x 450`, draw and hit-test in that logical space, and
convert pointer events with `SDL_ConvertEventToRenderCoordinates`. For an
adaptive layout, use the renderer output dimensions and convert input into the
same coordinate space before hit-testing. Log both sizes while resizing or
moving the window between displays to see what your machine reports.

Choose the strategy when setting up the renderer: use
`SDL_SetRenderLogicalPresentation` for a fixed design canvas, or recalculate an
adaptive layout from the renderer output dimensions. In either case, convert
pointer events into the same coordinate space used by hit-testing.

When creating a window that should use a high-density display, SDL3's flag is
`SDL_WINDOW_HIGH_PIXEL_DENSITY`. Do not copy the old SDL2
`SDL_WINDOW_ALLOW_HIGHDPI` spelling into new SDL3 code.

Test the scale behavior rather than assuming one monitor:

| Test | What to verify |
| --- | --- |
| 1920x1080 at 100% | baseline control size and hit-testing |
| 3840x2160 at 100% | more available space without automatically enlarging controls |
| 150% or 200% scale | controls and text remain readable; input still hits the drawn target |
| Move between mixed-scale displays | refresh layout and font metrics without losing focus or selection |

### Files that travel and files that belong to the user

An asset that ships with the game is not the same as a save file. Do not assume
the working directory is the folder containing the executable, or that an
application can write beside its executable.

- `SDL_GetBasePath()` returns a borrowed `const char *` for files shipped beside
  the application. Do not modify or free it.
- `SDL_GetPrefPath(org, app)` returns an allocated writable per-user path.
  Release that returned pointer with `SDL_free()`.
- Keep asset paths and save paths separate. A packaged application may store
  its assets in a read-only bundle.

```c
const char *assets = SDL_GetBasePath(); /* borrowed; do not SDL_free */
char *saves = SDL_GetPrefPath("Example", "FieldGuide"); /* owned */
if (!assets) SDL_Log("SDL_GetBasePath: %s", SDL_GetError());
if (saves) {
    /* Read or write files under saves. */
    SDL_free(saves);
}
```

Browser builds need extra care: the in-memory file system is not automatically
the same thing as permanent browser storage. If users must keep progress,
configure and test the Emscripten file-system persistence flow and offer an
export or backup for important data.

### Input is not one-size-fits-all

The same app may receive a mouse, touch, game controller, hardware keyboard,
on-screen keyboard, or text input method. Make important actions reachable
without a mouse. Keep keyboard shortcuts separate from typed text, and test
text entry with an input method that can compose characters.

Touch can produce mouse-like events as well as SDL touch events. Decide which
event path your UI uses so a single tap does not trigger an action twice.
Test both event types on a real touch device; desktop mouse simulation cannot
prove that the on-screen keyboard or gestures behave correctly.

When a text editor is active, give the platform the caret rectangle with
`SDL_SetTextInputArea(window, &rect, cursor)`. That rectangle and cursor offset
use window coordinates, not renderer coordinates. Recompute them after the
editor moves or scrolls so an input method can position its suggestions near
the caret. Query `SDL_GetWindowSafeArea()` for notches and system UI; keyboard
avoidance is a separate layout problem. On phones, measure whether the
platform resizes or pans the app before applying your own offset, or the
content may move twice.

### Optional portability note: audio

Audio is outside this guide's runnable lessons, but it has platform-specific
rules too. Do not assume that an audio device is always available. SDL3 audio
streams can convert application samples to the device's format and queue data;
check each open/write result and resume a newly opened stream when it is ready.
Keep file I/O, allocations, and network work out of audio callbacks. On mobile,
pause or resume deliberately with the app lifecycle. In browsers, sound
commonly needs to begin after a user gesture. See the
[SDL3 audio documentation](https://wiki.libsdl.org/SDL3/CategoryAudio) for a
complete audio example.

### Windows, mobile, and browser windows

On desktop, a user may open several windows. Window-specific events and many
input events include a window ID; use it rather than assuming that the main
window is always the one being used. App-wide events such as
`SDL_EVENT_QUIT` do not belong to one window. Also handle a window close
request separately from the app-wide quit event.

Mobile apps commonly have one full-screen view and can be suspended while
another app is active. A browser app usually has one canvas and can be paused
or throttled when its tab is hidden. Keep the app usable with one window and
save important state at reasonable checkpoints.

Some renderers can lose their graphics resources after a device reset. If the
app handles `SDL_EVENT_RENDER_DEVICE_RESET` or
`SDL_EVENT_RENDER_TARGETS_RESET`, recreate or reload the affected resources;
do not expect a texture handle to remain valid forever.

### Try it yourself

1. In `examples/hello-sdl3/`, keep the panel centered at several window sizes.
   Log the window and renderer output sizes, then compare them on a
   high-density display if one is available.
2. Add one persistent setting under `SDL_GetPrefPath()` and make sure asset
   loading does not depend on which directory the user launched the program
   from.
3. Trace a click from the event that changes application data to the renderer
   calls that display it. Identify which data should survive a renderer reset.
