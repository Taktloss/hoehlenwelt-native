#!/bin/sh
# One scenario with a set of native functions, screenshots compared with an
# original run (made once into $REF): prints "same" or the differing shots.
#   tools/bisect_run.sh SCENARIO NATIVE_SPEC [extra VAR=VALUE...]
# REF (default $TMPDIR/hwsaga-ref-<scenario>) caches the original run.
# Timing-tolerant shots (t*) are skipped unless STRICT=1 (for a single
# native function the timing is the original's: all shots must match).
set -u
scen=$1
spec=$2
shift 2
name=$(basename "$scen" .txt)
base=${TMPDIR:-/tmp}
ref=${REF:-$base/hwsaga-ref-$name}
one() { # dir spec extra...
	d=$1; s=$2; shift 2
	mkdir -p "$d" "$d.save"
	cp tests/saves/* "$d.save/" 2>/dev/null
	env "$@" HWSAGA_NATIVE="$s" HWSAGA_SAVEDIR="$d.save" HWSAGA_DETERMINISTIC=1 HWSAGA_SHOTS="$d" \
		HWSAGA_SCRIPT="$scen" SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy build/hwsaga ../HW.CUE >"$d.log" 2>&1
}
[ -d "$ref" ] || one "$ref" none
out=$(mktemp -d "$base/hwsaga-bisect.XXXXXX")
one "$out/run" "$spec" "$@"
res=""
for f in "$ref"/*.bmp; do
	s=$(basename "$f")
	[ "${STRICT:-0}" = 1 ] || case $s in t*) continue ;; esac
	cmp -s "$f" "$out/run/$s" || res="$res $s"
done
grep -m3 "CPU:\|VERIFY" "$out/run.log"
[ -z "$res" ] && echo same || echo "differs:$res"
echo "log: $out/run.log"
