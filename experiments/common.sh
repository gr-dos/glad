# Sourced by build32 and trial16: sets up the compiler, and prepare DIR PATCH,
# which makes DIR afresh with the game's source (not the level editor's),
# with LF line ends, and PATCH applied.
set -eu
here=${EXPERIMENTS:-$(cd "$(dirname "$0")" && pwd)}; build=$(dirname "$here")/build
export WATCOM="$build/watcom" PATH="$build/watcom/binl64:$PATH" LC_ALL=C
unset INCLUDE
[ -d "$build/watcom" ] || { echo "run experiments/fetch first" >&2; exit 1; }
prepare() {
  rm -rf "$1"; mkdir -p "$1"
  for f in "$build"/openglad/*.cpp "$build"/openglad/*.h; do
    case $f in */scen.cpp | */scen.h) ;; *) tr -d '\r' < "$f" > "$1/$(basename "$f")" ;; esac
  done
  (cd "$1" && patch -s -p1 < "$2")
}
