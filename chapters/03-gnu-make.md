---
layout: chapter
title: Make the build understandable
overline: Build skills
lede: Read the small GNU Make file, learn what each variable does, and keep generated files out of your source.
nav_label: GNU Make
nav_group: Build skills
nav_order: 3
permalink: /chapters/03-gnu-make/
---

## See the compiler steps

From the repository root, build the first stage without Make once. These
commands assume a Unix-like shell and a working SDL3 pkg-config installation.

![C source, object, linker and executable]({{ '/assets/workshop/build-flow.svg' | relative_url }})

```sh
mkdir -p /tmp/color-counter-lab
cc $(pkg-config --cflags sdl3) -c examples/workshop/01-window/main.c     -o /tmp/color-counter-lab/main.o
cc /tmp/color-counter-lab/main.o $(pkg-config --libs sdl3)     -o /tmp/color-counter-lab/color-counter
/tmp/color-counter-lab/color-counter
```

The first command creates an object file. The second links that object with
SDL3. The library flags come after the object so linkers can resolve its
references. On Windows use the native instructions in Chapter 6.

## Write a small Makefile

From the repository root, create a separate lab directory and copy the
first stage's source into it.

```sh
mkdir -p /tmp/color-counter-lab
cp examples/workshop/01-window/main.c /tmp/color-counter-lab/
cd /tmp/color-counter-lab
```

Save the following as `Makefile` in that directory. Recipe lines start
with a **tab**.

```makefile
app: main.o
	cc main.o $(shell pkg-config --libs sdl3) -o app

main.o: main.c
	cc $(shell pkg-config --cflags sdl3) -c main.c -o main.o
```

Run `make` in that directory. Run it again without editing anything and
Make should report that the target is up to date. Change the source, run
Make again, and observe the compile and link commands.

A target is the file before the colon. The files after it are prerequisites.
Make runs the recipe when a prerequisite is newer or the target is missing.

## Move to the workshop Makefile

Return to the guide checkout first with `cd -`.

```sh
make -C examples/workshop run STAGE=03-model
```

The next stage has several C files. The workshop Makefile uses
`$(wildcard $(STAGE)/*.c)` to find sources and
`$(patsubst ...)` to map them to objects under `build/`.
The pattern rule compiles each source separately. `$<` is the first
prerequisite, `$@` is the target, and `$^` is the list of prerequisites.
The `-MMD -MP` flags generate dependency files so changes to headers also
trigger recompilation.

```sh
make -C examples/workshop STAGE=03-model
make -C examples/workshop STAGE=03-model
make -C examples/workshop -n STAGE=03-model
```

The second invocation should do no work. The `-n` option prints commands
that would run if targets were out of date. Change `model.c` and rebuild
to see only the affected object and executable rebuilt.

## Checkpoint

Why does changing `model.h` rebuild more than one source? What does the
linker add to the object files? Inspect `examples/workshop/Makefile` to find
the rule for `run` and the generated dependency files.

## Common errors

| Message | First check |
| --- | --- |
| `missing separator` | Replace leading spaces in the recipe with a tab. |
| `Package sdl3 was not found` | Check the SDL3 development installation and `PKG_CONFIG_PATH`. |
| `undefined reference to SDL_Init` | Check the library flags and their position after objects. |
| `SDL3/SDL.h: No such file` | Check `pkg-config --cflags sdl3`. |

The separate `examples/portable-make/` project demonstrates larger
platform-specific Make fragments and a host-only model test. Start with the
small rules above before reading its platform settings.

<details markdown="1">
<summary>Checkpoint answers</summary>

A changed header makes each object that includes it out of date. The generated
`.d` files record those relationships. The linker combines object code with
the SDL3 library references needed by the executable. `$@` names the target
being built.

</details>
