#!/usr/bin/env bash
#-----------------------------------------------------------#
# Builds the Linux plugin in a Debian container and packs   #
# it as dist/<name>.tar.gz. Used by .gitlab-ci.yml.         #
#                                                           #
# Usage: bash tools/ci-build-linux.sh <name>                #
#                                                           #
#   SPDX-License-Identifier: GPL-2.0-or-later               #
#-----------------------------------------------------------#
set -euo pipefail

name="$1"
build_type="${BUILD_TYPE:-Release}"
build_dir="build/$name"
package_dir="package/$name"

export DEBIAN_FRONTEND=noninteractive
apt-get update
apt-get install -y --no-install-recommends \
    build-essential ca-certificates cmake ninja-build pkg-config qt6-base-dev libgl1-mesa-dev

cmake -S OpenRGB-Wallpaper-Engine-Plugin -B "$build_dir" -G Ninja -DCMAKE_BUILD_TYPE="$build_type"
cmake --build "$build_dir" --target AnOpenRGBWallpaperPlugin --parallel

plugin="$(find "$build_dir" -name AnOpenRGBWallpaperPlugin.so -type f -print -quit)"
test -n "$plugin"

mkdir -p "$package_dir" dist
cp "$plugin" LICENSE "$package_dir/"
tar -C "$package_dir" -czf "dist/$name.tar.gz" .
