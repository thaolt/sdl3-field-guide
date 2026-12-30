---
layout: chapter
title: Follow the SDL application loop
overline: Foundations
lede: Learn the start-up, event, render, and shutdown pattern used by a small SDL3 application.
nav_label: SDL lifecycle
nav_group: Foundations
nav_order: 2
permalink: /chapters/02-sdl-lifecycle/
---

## Four stages, repeated

A small SDL3 program follows a simple rhythm:

1. **Start SDL** and create the window and renderer.
2. **Read events** until the event queue is empty.
3. **Update and draw** the current frame.
4. **Release resources** when the program is asked to stop.

The `hello-sdl3` starter shows the familiar `main` plus `SDL_PollEvent` loop.
It keeps the window responsive by checking all pending events before drawing.
If you handle only one event per frame, a busy queue can make input feel
delayed. The five progressive lessons use SDL3's optional callback entry
points, which let SDL own the outer loop.

## Let SDL drive the outer loop when it helps

Include `SDL_main.h` once in the source file that defines the entry point. To
use callbacks, define `SDL_MAIN_USE_CALLBACKS` before that include and do not
write your own `main` function:

```c
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]);
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event);
SDL_AppResult SDL_AppIterate(void *appstate);
void SDL_AppQuit(void *appstate, SDL_AppResult result);
```

- `SDL_AppInit` initializes SDL, allocates an application-state structure, and
  creates the first window. Store the state pointer before later startup work
  so partial setup can still be cleaned up.
- `SDL_AppEvent` handles one event and returns promptly.
- `SDL_AppIterate` performs one update/draw step. It is not another place for
  an infinite loop or `SDL_PollEvent`.
- `SDL_AppQuit` releases your resources. SDL calls `SDL_Quit()` after this
  callback, so the example does not call it a second time.

Return `SDL_APP_CONTINUE` to keep running, `SDL_APP_SUCCESS` to finish normally,
or `SDL_APP_FAILURE` when startup or an important operation fails. SDL calls
`SDL_AppQuit` during normal shutdown, including when `SDL_AppInit` requests
termination, so cleanup must tolerate partially initialized handles.

Callbacks are not a shortcut around thread safety. SDL normally delivers its
own events serially, but an event pushed by another thread can cause
`SDL_AppEvent` to run concurrently with iteration or shutdown. The lessons
have no worker threads. If you later use `SDL_PushEvent` from workers, protect
shared state and never call renderer functions from those workers.

The callback model is a good fit when SDL must coordinate a platform's main
loop, especially on mobile and in a browser. A classic `main` loop remains
useful for learning and desktop tools. Pick one entry-point model for a target;
do not combine a callback loop with a second private event loop.

## Events tell you what happened

SDL events are messages such as “the window close button was pressed” or “the
left mouse button went down.” They are not the same as asking for the current
state of a device.

This is the event-dispatch part of a larger loop, not a complete function; the
surrounding code has already declared `SDL_Event event` and `bool running`.
The example handles:

```c
while (SDL_PollEvent(&event)) {
    switch (event.type) {
        case SDL_EVENT_QUIT:
            running = false;
            break;
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            /* Check which window asked to close. */
            break;
        case SDL_EVENT_KEY_DOWN:
            /* Read event.key.key for a key such as SDLK_ESCAPE. */
            break;
        default:
            break;
    }
}
```

With one window, it is easy to assume every event belongs to that window. With
multiple windows, check the event's `windowID` and route it to the matching
window. Some events, such as the application-wide quit event, do not belong to
one window.

SDL3 event constants use names such as `SDL_EVENT_QUIT` and
`SDL_EVENT_KEY_DOWN`. SDL2 examples often use older `SDL_QUIT` and
`SDL_KEYDOWN` names. Use SDL3 documentation and SDL3 headers for this project.

## Keys are not typed text

A key event answers questions like “which key was pressed?” It is useful for
game controls, shortcuts, and navigation. It is not a safe way to collect text:
keyboard layouts, dead keys, accents, and input methods can turn a key press
into different text.

When a text field has focus:

- Start SDL text input for its window with `SDL_StartTextInput(window)`.
- Handle `SDL_EVENT_TEXT_INPUT` for committed text.
- Handle `SDL_EVENT_TEXT_EDITING` separately if the UI needs to show text that
  is still being composed by an input method.
- Stop text input when the field no longer needs it.

Do not append both a key event and a text-input event to a text field. That
often inserts the same character twice and fails for international input.
Password fields need the same care: display masking is not a replacement for
protecting saved data or network traffic.

The text lesson shows committed and composing text separately. Its deletion
example removes one UTF-8 code point, not necessarily one visible character:
an accented letter can contain multiple code points, and emoji can join
several code points into one displayed symbol. A production editor needs
Unicode-aware cursor movement and deletion. `SDL_RenderDebugText` is an
ASCII-oriented learning aid, not a production font or text-layout engine.

## A frame is a complete picture

For the starter, each loop iteration clears the renderer, fills a rectangle,
and presents the finished image. In callback mode, that work happens once per
call to `SDL_AppIterate`. `SDL_RenderPresent` is the point at which the
completed frame is shown. Do not assume that the rendering backend is the same
on every computer; SDL may use a different renderer driver on another device.

The example uses `SDL_GetRenderOutputSize` for the drawable width and height.
On a high-density display, those pixel dimensions can differ from the logical
window size. This matters when a rectangle should line up with pixels or the
entire drawable area.

## Time and waiting

The sample waits 16 milliseconds after rendering to keep the simple demo from
spinning as fast as possible. It is a teaching aid, not a frame-rate system.
A real animation should measure elapsed time and update by that elapsed time;
otherwise it runs at a different speed on a fast and a slow computer.

Renderer vertical synchronization may already pace frames. Avoid adding a
large fixed delay on top of it without measuring, or the application can feel
needlessly slow. If no animation is active, an event-waiting approach can save
power. In callback mode SDL schedules the next iteration; return promptly.
On a browser target, a callback avoids blocking the browser with a private
infinite loop.

## Try it yourself

1. Add a key that selects a specific color instead of cycling through all colors.
2. Add a counter that increases on each left click and changes the panel width.
3. Print the renderer name using `SDL_GetRendererName` and compare computers.
4. Create a second window and route close and keyboard events by their `windowID`.

The official [SDL3 overview](https://wiki.libsdl.org/SDL3/FrontPage) and
[SDL3 migration guide](https://wiki.libsdl.org/SDL3/README-migration) are useful
references when an API example does not match the version you installed.
