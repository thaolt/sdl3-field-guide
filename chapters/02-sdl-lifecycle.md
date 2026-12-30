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

The loop in the starter app keeps the window responsive by checking all pending
events before drawing. If you handle only one event per frame, a busy queue can
make input feel delayed.

## Events tell you what happened

SDL events are messages such as “the window close button was pressed” or “the
left mouse button went down.” They are not the same as asking for the current
state of a device.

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

## A frame is a complete picture

For the starter, each loop iteration clears the renderer, fills a rectangle,
and presents the finished image. `SDL_RenderPresent` is the point at which the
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
power. On a browser target, the main thread must also yield often enough for
the browser to paint and deliver input.

## Try it yourself

1. Add a key that selects a specific color instead of cycling through all colors.
2. Add a counter that increases on each left click and changes the panel width.
3. Print the renderer name using `SDL_GetRendererName` and compare computers.
4. Create a second window and route close and keyboard events by their `windowID`.

The official [SDL3 overview](https://wiki.libsdl.org/SDL3/FrontPage) and
[SDL3 migration guide](https://wiki.libsdl.org/SDL3/README-migration) are useful
references when an API example does not match the version you installed.
