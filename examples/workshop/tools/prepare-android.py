"""Generate a disposable Android project using the pinned SDL source template."""
import argparse
from pathlib import Path
import shutil
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("sdl_source", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    source = args.sdl_source.resolve()
    root = Path(__file__).resolve().parents[1]
    output = args.output.resolve()
    expected = root / "build/android-generated"
    if output != expected:
        parser.error(f"output must be {expected}")
    generator = source / "build-scripts/create-android-project.py"
    version = source / "include/SDL3/SDL_version.h"
    if not generator.is_file() or not version.is_file():
        parser.error("SDL_SOURCE must point to an SDL source checkout")
    import re
    text = version.read_text()
    numbers = [re.search(rf"#define\s+SDL_{part}_VERSION\s+(\d+)", text)
               for part in ("MAJOR", "MINOR", "MICRO")]
    if not all(numbers) or tuple(int(n.group(1)) for n in numbers) != (3, 4, 22):
        parser.error("this workshop pins SDL 3.4.22 for the Android template")
    marker = output / ".workshop-generated"
    if output.exists() and not marker.is_file():
        parser.error(f"refusing to replace unmarked directory {output}")
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as tmp:
        temp = Path(tmp)
        files = sorted((root / "05-layout").glob("*.c"))
        subprocess.run(["python3", str(generator), "--variant", "symlink",
                        "--output", str(temp), "org.example.colorcounter",
                        *map(str, files)], check=True)
        project = temp / "org.example.colorcounter"
        native = project / "app/jni/src"
        for header in (root / "05-layout").glob("*.h"):
            shutil.copy2(header, native / header.name)
        manifest = project / "app/src/main/AndroidManifest.xml"
        manifest.write_text(manifest.read_text().replace(
            '<uses-permission android:name="android.permission.VIBRATE" />', ''))
        strings = project / "app/src/main/res/values/strings.xml"
        strings.write_text(strings.read_text().replace("SDL App", "Color Counter"))
        (temp / ".workshop-generated").touch()
        if output.exists():
            shutil.rmtree(output)
        # Move the temporary directory's contents, leaving its container in place.
        output.mkdir()
        (output / ".workshop-generated").touch()
        shutil.move(str(project), output / project.name)


if __name__ == "__main__":
    main()
