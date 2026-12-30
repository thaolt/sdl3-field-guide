# Progressive SDL3 lessons

These five small applications build on one another. Each file is a complete
SDL3 program using SDL's main callbacks, so it can run without a private
blocking event loop.

Install GNU Make, a C compiler, `pkg-config`, and SDL3 development files, then
run commands from this directory:

```sh
pkg-config --modversion sdl3
make list
make run LESSON=01-window
make run LESSON=02-move
make run LESSON=03-counter
make run LESSON=04-save
make run LESSON=05-text
```

`make run` without `LESSON` opens the first window lesson. The selected lesson
is built under `build/native/`; `make clean` removes generated lesson builds.

For the browser, activate an Emscripten SDK that includes its SDL3 port, then
build one lesson and serve the output over HTTP:

```sh
make web LESSON=03-counter
python3 -m http.server 8000 --directory build/web
```

Open `http://localhost:8000/03-counter.html`. The Web build uses the
Emscripten SDL3 port, not the host's SDL3 library from `pkg-config`.
