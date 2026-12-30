#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"
THEME_DIR=${THEME_DIR:-"$ROOT/build/jekyll-document-theme"}
case "$THEME_DIR" in
    /*) ;;
    *) THEME_DIR="$ROOT/$THEME_DIR" ;;
esac

if [ ! -d "$THEME_DIR/_layouts" ] || [ ! -d "$THEME_DIR/_includes" ] ||
   [ ! -d "$THEME_DIR/assets" ]; then
    printf 'Local theme not found at %s\n' "$THEME_DIR" >&2
    printf 'Clone thaolt/jekyll-document-theme there, or set THEME_DIR.\n' >&2
    exit 1
fi
for tool in jekyll python3; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        printf 'The %s command is required for this preview.\n' "$tool" >&2
        exit 1
    fi
done

PREVIEW_DIR=$(mktemp -d "${TMPDIR:-/tmp}/sdl3-field-guide-preview.XXXXXX")
cleanup() {
    rm -rf "$PREVIEW_DIR"
}
trap cleanup EXIT

mkdir -p "$PREVIEW_DIR/includes" "$PREVIEW_DIR/site"
cp -R "$THEME_DIR/_includes/." "$PREVIEW_DIR/includes/"
if [ -d "$ROOT/_includes" ]; then
    cp -R "$ROOT/_includes/." "$PREVIEW_DIR/includes/"
fi

INCLUDES_DIR=$(python3 -c \
    'import os, sys; print(os.path.relpath(sys.argv[1], sys.argv[2]))' \
    "$PREVIEW_DIR/includes" "$ROOT")
LAYOUTS_DIR=$(python3 -c \
    'import os, sys; print(os.path.relpath(sys.argv[1], sys.argv[2]))' \
    "$THEME_DIR/_layouts" "$ROOT")
cat > "$PREVIEW_DIR/preview.yml" <<EOF
baseurl: ""
layouts_dir: "$LAYOUTS_DIR"
includes_dir: "$INCLUDES_DIR"
EOF

jekyll build \
    --config "$ROOT/_config.yml,$PREVIEW_DIR/preview.yml" \
    --destination "$PREVIEW_DIR/site"
mkdir -p "$PREVIEW_DIR/site/assets"
cp -R "$THEME_DIR/assets/." "$PREVIEW_DIR/site/assets/"

python3 -m http.server "${PORT:-8000}" \
    --bind "${HOST:-127.0.0.1}" \
    --directory "$PREVIEW_DIR/site"
