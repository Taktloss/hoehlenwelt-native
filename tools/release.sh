#!/bin/sh
# Builds a release locally (no GitHub Actions) and publishes it:
#   tools/release.sh TAG [--no-upload]
# From the tag in a temporary git worktree: Windows x64 (cross-compiled
# with MinGW-w64, cmake/mingw-w64.cmake) and Linux x86_64 (in an Ubuntu
# 22.04 container, tools/release-linux.Containerfile, so it runs on glibc
# 2.35 and newer); SDL2 linked statically. The archives go to dist/TAG/,
# then `gh release create`. macOS needs a Mac. NOTES=file puts that file's
# text above the standard notes.
set -eu
cd "$(dirname "$0")/.."
tag=$1
git rev-parse -q --verify "refs/tags/$tag" >/dev/null || { echo "no tag $tag" >&2; exit 1; }
root=$(pwd)
out=$root/dist/$tag
work=$(mktemp -d "${TMPDIR:-/tmp}/hwsaga-release.XXXXXX")
trap 'git -C "$root" worktree remove --force "$work/src" 2>/dev/null; rm -rf "$work"' EXIT
git worktree add -q --detach "$work/src" "$tag"
mkdir -p "$out"
src=$work/src
# the toolchain file may be newer than the tag
[ -f "$src/cmake/mingw-w64.cmake" ] || { mkdir -p "$src/cmake"; cp cmake/mingw-w64.cmake "$src/cmake/"; }

# Windows (downloads the SDL sources, which the Linux build reuses)
cmake -S "$src" -B "$work/win" -G Ninja -DCMAKE_BUILD_TYPE=Release -DHWSAGA_BUNDLE_SDL=ON \
	-DCMAKE_TOOLCHAIN_FILE="$src/cmake/mingw-w64.cmake" >/dev/null
cmake --build "$work/win"
mkdir -p "$work/pkg-win/hwsaga"
cp "$work/win/hwsaga.exe" "$src/README.md" "$src/LICENSE" "$work/pkg-win/hwsaga/"
[ -f "$src/src/menufont-OFL.txt" ] && cp "$src/src/menufont-OFL.txt" "$work/pkg-win/hwsaga/"
[ -d "$src/docs/images" ] && mkdir -p "$work/pkg-win/hwsaga/docs" && cp -r "$src/docs/images" "$work/pkg-win/hwsaga/docs/"
x86_64-w64-mingw32-strip "$work/pkg-win/hwsaga/hwsaga.exe"
rm -f "$out/hwsaga-windows-x64.zip"
(cd "$work/pkg-win" && zip -qr "$out/hwsaga-windows-x64.zip" hwsaga)

# Linux (CMake 3.22 in the container cannot fetch SDL itself)
img=localhost/hwsaga-build:22.04
podman image exists "$img" || podman build -t "$img" -f tools/release-linux.Containerfile tools
podman run --rm -v "$work:$work:Z" -w "$work" "$img" sh -c "
	cmake -S '$src' -B '$work/linux' -G Ninja -DCMAKE_BUILD_TYPE=Release -DHWSAGA_BUNDLE_SDL=ON \
		-DFETCHCONTENT_SOURCE_DIR_SDL2='$work/win/_deps/sdl2-src' \
		-DCMAKE_EXE_LINKER_FLAGS='-static-libstdc++ -static-libgcc' >/dev/null &&
	cmake --build '$work/linux'"
mkdir -p "$work/pkg-linux/hwsaga"
cp "$work/linux/hwsaga" "$src/README.md" "$src/LICENSE" "$work/pkg-linux/hwsaga/"
[ -f "$src/src/menufont-OFL.txt" ] && cp "$src/src/menufont-OFL.txt" "$work/pkg-linux/hwsaga/"
[ -d "$src/docs/images" ] && mkdir -p "$work/pkg-linux/hwsaga/docs" && cp -r "$src/docs/images" "$work/pkg-linux/hwsaga/docs/"
strip "$work/pkg-linux/hwsaga/hwsaga"
tar -C "$work/pkg-linux" -czf "$out/hwsaga-linux-x86_64.tar.gz" hwsaga

ls -l "$out"
[ "${2:-}" = --no-upload ] && exit 0
intro=""
[ -n "${NOTES:-}" ] && intro="$(cat "$NOTES")

"
gh release create "$tag" "$out"/* --verify-tag \
	--title "Die Höhlenwelt-Saga $tag" \
	--notes "${intro}Native Version für Linux und Windows. Spieldaten sind nicht enthalten: Du brauchst das CD-Image (HW.CUE + HW.BIN) oder die Dateien der Original-CD. Anleitung siehe README.

- **Windows:** hwsaga-windows-x64.zip entpacken, HW.CUE auf hwsaga.exe ziehen.
- **Linux:** hwsaga-linux-x86_64.tar.gz entpacken, ./hwsaga/hwsaga /pfad/zu/HW.CUE (läuft ab Ubuntu 22.04 / glibc 2.35)"
