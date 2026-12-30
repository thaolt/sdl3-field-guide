# Color Counter workshop

Follow Chapters 1–4 of the handbook for the source walkthrough. Each directory
is a complete stage. Commands below run from the guide repository root.

## Desktop

Install a C compiler, GNU Make, pkg-config and SDL3 development files
(SDL 3.2 or later). The Makefile detects Linux, macOS and MSYS2 hosts and puts
outputs under
`build/<platform>/<toolchain>/<architecture>/<configuration>/<stage>/`.
Use `gmake` if needed on macOS. On Windows use the MSYS2 UCRT64 terminal and
add `PLATFORM=windows ARCH=x86_64 EXE=.exe CC=gcc` to the desktop commands.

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

Verification on the current Linux host used GCC 16.2.1 for both host `cc` and
`x86_64-w64-mingw32-gcc`, and SDL3 3.4.22 from native and MinGW `pkg-config`
installations. These commands were run from the guide repository root:

```sh
for stage in 01-window 02-button 03-model 04-save 05-layout; do
    make -C examples/workshop -j8 STAGE="$stage"
done
make -C examples/workshop -j8 STAGE=05-layout CONFIG=release
make -C examples/workshop -j8 test STAGE=03-model
make -C examples/workshop -j8 test-ui
make -C examples/workshop -j8 STAGE=05-layout PLATFORM=windows \
    ARCH=x86_64 CONFIG=debug EXE=.exe \
    CC=x86_64-w64-mingw32-gcc \
    PKG_CONFIG=x86_64-w64-mingw32-pkg-config
file \
    examples/workshop/build/windows/x86_64-w64-mingw32-gcc/x86_64/debug/05-layout/color-counter.exe
x86_64-w64-mingw32-objdump -p \
    examples/workshop/build/windows/x86_64-w64-mingw32-gcc/x86_64/debug/05-layout/color-counter.exe \
    | grep "DLL Name"
```

The model test passed, and `test-ui` passed with SDL's dummy video driver and
an isolated settings directory. The final Linux debug and release executables
are at `examples/workshop/build/linux/cc/x86_64/debug/05-layout/color-counter`
and
`examples/workshop/build/linux/cc/x86_64/release/05-layout/color-counter`. The
Windows cross-build produced a PE32+ x86-64 executable at
`examples/workshop/build/windows/x86_64-w64-mingw32-gcc/x86_64/debug/05-layout/color-counter.exe`.
Its imports include `SDL3.dll`, `KERNEL32.dll` and `msvcrt.dll`. This checks
compilation and linkage, not a native Windows launch or DLL packaging.

The Android project generator was checked with SDL 3.4.22, but the APK/device
build remains unverified. Native Windows, macOS, iOS and browser runs also
require their target environments; Emscripten and Xcode were not available
here. Test on real devices before shipping.

`make -C examples/workshop clean` removes this workshop's generated build
directory, including the generated Android project. Keep source edits and
signing keys outside it.
