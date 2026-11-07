#!/bin/sh
# Regression test for the native port.
#
#   tests/regress.sh BUILD/hwsaga /path/to/HW.CUE [scenario.txt]
#
# Runs the scenario twice with the virtual clock: once with all native
# functions switched off (pure original code) and once with all of them on
# and verified against the original. Fails if the verifier reports a
# mismatch or if a screenshot from a stable point differs. Screenshots
# named "t*" are taken in the middle of animations and only reported.
set -u
exe=$1
game=$2
scenario=${3:-$(dirname "$0")/smoke.txt}
out=${TMPDIR:-/tmp}/hwsaga-regress.$$
mkdir -p "$out/orig" "$out/native"

run() {
	dir=$1
	shift
	env "$@" HWSAGA_DETERMINISTIC=1 HWSAGA_SHOTS="$out/$dir" HWSAGA_SCRIPT="$scenario" \
		SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy "$exe" "$game" >"$out/$dir.log" 2>&1
}

run orig HWSAGA_NATIVE=none
run native HWSAGA_VERIFY=all HWSAGA_VERIFY_MAX=${HWSAGA_VERIFY_MAX:-50}

status=0
if grep -q "VERIFY" "$out/native.log"; then
	echo "verifier mismatches:"
	grep "VERIFY" "$out/native.log" | head -20
	status=1
fi
if grep -q "CPU:" "$out/native.log"; then
	echo "CPU fault in the native run:"
	grep -A2 "CPU:" "$out/native.log"
	status=1
fi
for f in "$out"/orig/*.bmp; do
	name=$(basename "$f")
	if ! cmp -s "$f" "$out/native/$name"; then
		case $name in
		t*) echo "note: $name differs (timing)" ;;
		*) echo "screenshot $name differs"; status=1 ;;
		esac
	fi
done
grep "verification:" -A200 "$out/native.log" | sed 's/^\[hw\] //'
if [ $status -eq 0 ]; then
	echo "OK"
	rm -rf "$out"
else
	echo "FAILED, output in $out"
fi
exit $status
