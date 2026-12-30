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

## Follow one click

Run the next stage from the repository root.

```sh
make -C examples/workshop run STAGE=02-button
```

Click the colored rectangle or press Space. Its color cycles through orange,
teal and yellow. Clicking outside the rectangle leaves it unchanged.
Escape closes the app.

![SDL callback sequence]({{ '/assets/workshop/event-loop.svg' | relative_url }})

SDL calls the event and frame functions as needed. The diagram shows their
roles, and the exact order and number of calls can vary. The program stores
the current color index in `App`. Drawing reads that index on each frame.

## From input to state

Find `SDL_AppEvent` in the source below. A left-button event contains a
position. The code converts it to the renderer's logical coordinates and
checks whether it lies inside the button. Space calls the same
`increment` function. The modulo operation wraps index 2 back to 0.

The logical presentation uses an 800 by 450 canvas. SDL scales it to the
window and adds bars when needed. This makes the drawing and hit test use
the same coordinates even after resizing.

The keyboard event changes app state; the next frame reads that state:

```c
if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat &&
    event->key.key == SDLK_SPACE) {
    increment(app);
}
```

The full source also shows pointer-coordinate conversion and the button hit test.
{% include workshop/02-button.md %}

## Try it and check your result

1. Change the second color in `colors` to blue. Rebuild and click twice.
2. Resize the window and click the center of the rectangle.
3. Change the modulo divisor to 2. Predict which colors will appear, then
   run it. Restore the divisor to 3.

**Checkpoint** What changes during a click, and what gets read during
drawing? Why should the click coordinates be converted?

## Alternative entry point

Desktop programs can also use `main` and drain the event queue with
`SDL_PollEvent`. The workshop uses callbacks so SDL can coordinate the
main loop on mobile and in the browser. The original desktop starter in
`examples/hello-sdl3/` demonstrates the polling form.

```c
while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) running = false;
    }
    /* Update state and draw one frame here. */
}
```

This fragment illustrates the loop only. A complete polling application must
also initialize SDL, handle window-close events, draw and release resources.

## Reference on timing and input

SDL events describe changes, while keyboard state can describe held keys.
For animation, measure elapsed time and use it to update movement. Avoid
blocking the callback with a private loop. Text entry uses
`SDL_StartTextInput`, `SDL_EVENT_TEXT_INPUT` and
`SDL_EVENT_TEXT_EDITING` for composition. Stop text input when the field
loses focus. A key code alone cannot represent all typed text.

Keep rendering on the main thread. Events pushed from another thread can
cause the event callback to run concurrently, so protect shared state if
you add worker threads.

### Checkpoint answer

The event changes the color index in the app state. Drawing reads that index
to select a color. Coordinate conversion accounts for the logical canvas
being scaled or letterboxed inside the window.
