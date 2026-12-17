#!/usr/bin/env bash
# Adds Kindle Remote to a CrossPoint source tree.
#
#   scripts/apply.sh path/to/crosspoint-reader
#
# Safe to run twice: every step checks whether it is already done.
set -euo pipefail

here="$(cd "$(dirname "$0")/.." && pwd)"
target="${1:?usage: scripts/apply.sh path/to/crosspoint-reader}"
target="$(cd "$target" && pwd)"
marker="STR_KINDLE_REMOTE:"  # first key of our strings; the format has no comments

[ -f "$target/platformio.ini" ] && [ -d "$target/src/activities" ] ||
  { echo "error: $target does not look like a CrossPoint checkout" >&2; exit 1; }

echo "Kindle Remote -> $target"

# 1. Our source files.
rm -rf "$target/src/kindle_remote"
cp -R "$here/src/kindle_remote" "$target/src/kindle_remote"
echo "  copied src/kindle_remote"

# 2. The small edits to CrossPoint's own files (menu entry, Bluetooth roles).
if git -C "$target" apply --reverse --check "$here/patches/crosspoint.patch" 2>/dev/null; then
  echo "  patch already applied"
else
  git -C "$target" apply "$here/patches/crosspoint.patch"
  echo "  applied patches/crosspoint.patch"
fi

# 3. Screen texts, appended to CrossPoint's translation files.
for fragment in "$here"/i18n/*.yaml; do
  dest="$target/lib/I18n/translations/$(basename "$fragment")"
  [ -f "$dest" ] || { echo "error: $dest not found" >&2; exit 1; }
  if grep -q "^$marker" "$dest"; then
    echo "  $(basename "$fragment") already has the strings"
  else
    [ -z "$(tail -c1 "$dest")" ] || echo >> "$dest"  # the file may lack a final newline
    cat "$fragment" >> "$dest"
    echo "  added strings to $(basename "$fragment")"
  fi
done

echo "Done. Build with: (cd \"$target\" && pio run -e gh_release)"
