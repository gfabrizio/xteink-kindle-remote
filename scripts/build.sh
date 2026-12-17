#!/usr/bin/env bash
# Builds the firmware from scratch: CrossPoint at the pinned tag + Kindle Remote.
#
#   scripts/build.sh            # writes dist/xteink-kindle-remote-<version>.bin
#
# Needs git and PlatformIO (`pio`) on the PATH; set PIO=/path/to/pio otherwise.
set -euo pipefail

here="$(cd "$(dirname "$0")/.." && pwd)"
pio="${PIO:-pio}"
crosspoint_version="$(tr -d '[:space:]' < "$here/CROSSPOINT_VERSION")"
version="$(tr -d '[:space:]' < "$here/VERSION")"
work="$here/build/crosspoint-$crosspoint_version"
env_name="${PIO_ENV:-gh_release}"

if [ ! -d "$work/.git" ]; then
  echo "Downloading CrossPoint $crosspoint_version..."
  git clone --quiet --depth 1 --branch "$crosspoint_version" \
    https://github.com/crosspoint-reader/crosspoint-reader.git "$work"
  git -C "$work" submodule update --init --recursive --depth 1 --quiet
fi

"$here/scripts/apply.sh" "$work"

# CI only: environments with custom_sdkconfig run a nested `pio run` from
# ~/.platformio/penv, which must use the same core as the outer one
# (same step as CrossPoint's own release workflow).
if [ "${PIN_PENV_CORE:-0}" = "1" ]; then
  (cd "$work" && "$pio" pkg install -e "$env_name")
  uv pip install --python ~/.platformio/penv/bin/python "pioarduino==6.1.19"
fi

echo "Building ($env_name)..."
(cd "$work" && "$pio" run -e "$env_name")

mkdir -p "$here/dist"
out="$here/dist/xteink-kindle-remote-$version-crosspoint-$crosspoint_version.bin"
cp "$work/.pio/build/$env_name/firmware.bin" "$out"
echo "Firmware: $out"
