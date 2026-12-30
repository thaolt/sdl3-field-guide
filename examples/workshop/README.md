# Color Counter workshop

Follow Chapters 1–4 of the handbook for the source walkthrough. Each directory
is a complete stage. Commands below run from the guide repository root.

## Desktop

Install a C compiler, GNU Make, pkg-config and SDL3 development files
(SDL 3.2 or later). Use `gmake` if needed on macOS. On Windows use the
MSYS2 UCRT64 terminal and pass `EXE=.exe`.

```sh
pkg-config --modversion sdl3
make -C examples/workshop run STAGE=01-window
make -C examples/workshop run STAGE=02-button
make -C examples/workshop run STAGE=03-model
make -C examples/workshop run STAGE=04-save
make -C examples/workshop run STAGE=05-layout
make -C examples/workshop test STAGE=03-model
```

The last stage uses the drawable size for layout and converts pointer
coordinates before hit testing. Click or tap the button, or press Space.
Stages 4 and 5 save the color index in the SDL preference directory. Debug
text is intentionally small and ASCII-oriented.

## Platform builds

- **Android** — Install the JDK, SDK platform 35, build tools and NDK
  28.2.13676358. Set ANDROID_HOME and accept licenses. Clone SDL tag
  `release-3.4.22`, then run
  `make -C examples/workshop android-package SDL_SOURCE=/absolute/path/to/SDL`.
  Use `android-install` with the same variable to install on an authorized
  device. The generator creates a disposable project in
  `build/android-generated` using SDL's upstream template. It replaces that
  generated directory on each invocation. Edit the workshop sources or the
  preparation script to make lasting changes. The template defaults to
  arm64-v8a.
- **iOS** — On macOS install Xcode and an iOS simulator runtime. Place the
  matching SDL3.xcframework at `platform/ios/SDL3.xcframework` within this
  workshop. Run `make -C examples/workshop ios-simulator`. For a device,
  open the Xcode project, set your signing team and a unique bundle ID,
  then select the device. The `ios-device` target uses the project's
  signing settings.
- **Web** — Activate an Emscripten SDK with the SDL3 port. Run
  `make -C examples/workshop web`, then
  `python3 -m http.server 8000 --directory examples/workshop/build/web`.
  Open http://localhost:8000/color-counter.html. The default browser
  filesystem is temporary. Persistent browser storage needs additional setup.

## Verification

`make -C examples/workshop test` runs the pure C model test. On Linux,
`make -C examples/workshop test-ui` runs a headless SDL dummy-driver smoke
test with an isolated settings directory. It checks event handling, drawing
and saving across a restart.

Linux compilation and headless tests were checked against SDL 3.4.22.
Android project generation was checked with that source release. The Android
SDK build, iOS project, Windows and macOS builds, and browser build require
verification on their respective platforms. Test on real devices before
shipping.

`make -C examples/workshop clean` removes this workshop's generated build
directory, including the generated Android project. Keep source edits and
signing keys outside it.
