#!/bin/sh
# Regression test for the native port.
#
#   tests/regress.sh BUILD/hwsaga /path/to/HW.CUE [scenario.txt ...]
#
# Without scenarios all tests/*.txt are run. Each scenario runs twice with the virtual clock: once with all native
# functions switched off (pure original code) and once with all of them on
# and verified against the original. Fails if the verifier reports a
# mismatch or if a screenshot from a stable point differs. Screenshots
# named "t*" are taken in the middle of animations and only reported.
#
# The runs are independent and go in parallel (JOBS, default: number of
# CPUs); the results are reported in scenario order afterwards.
set -u

# one run (called through xargs): DIR SCENARIO VAR=VALUE...
if [ "${1:-}" = "--run" ]; then
	shift
	dir=$1
	scenario=$2
	shift 2
	mkdir -p "$out/$dir" "$out/$dir.save"
	# every run gets its own save directory with the test savegames
	cp "$tests"/saves/* "$out/$dir.save/" 2>/dev/null
	env "$@" HWSAGA_SAVEDIR="$out/$dir.save" HWSAGA_DETERMINISTIC=1 HWSAGA_SHOTS="$out/$dir" HWSAGA_SCRIPT="$scenario" \
		SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy "$exe" "$game" >"$out/$dir.log" 2>&1
	exit 0
fi

exe=$1
game=$2
shift 2
tests=$(dirname "$0")
[ $# -eq 0 ] && set -- "$tests"/*.txt
out=${TMPDIR:-/tmp}/hwsaga-regress.$$
jobs=${JOBS:-$(nproc 2>/dev/null || echo 4)}
status=0
mkdir -p "$out"
export exe game out tests

for scenario in "$@"; do
	name=$(basename "$scenario" .txt)
	echo "$name-orig $scenario HWSAGA_NATIVE=none"
	echo "$name-native $scenario HWSAGA_VERIFY=all HWSAGA_VERIFY_MAX=${HWSAGA_VERIFY_MAX:-50}"
done | xargs -P "$jobs" -L 1 sh "$0" --run

for scenario in "$@"; do
	name=$(basename "$scenario" .txt)
	echo "== $name"
	log="$out/$name-native.log"
	if grep -q "VERIFY" "$log"; then
		echo "verifier mismatches:"
		grep "VERIFY" "$log" | head -20
		status=1
	fi
	if grep -q "CPU:" "$log"; then
		echo "CPU fault in the native run:"
		grep -A2 "CPU:" "$log"
		status=1
	fi
	for f in "$out/$name-orig"/*.bmp; do
		shot=$(basename "$f")
		if ! cmp -s "$f" "$out/$name-native/$shot"; then
			case $shot in
			t*) echo "note: $shot differs (timing)" ;;
			*) echo "screenshot $shot differs"; status=1 ;;
			esac
		fi
	done
	grep "verification:" -A400 "$log" | grep -v " calls        0 " | sed 's/^\[hw\] //'
done

if [ $status -eq 0 ]; then
	echo "OK"
	rm -rf "$out"
else
	echo "FAILED, output in $out"
fi
exit $status
