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
set -u
exe=$1
game=$2
shift 2
[ $# -eq 0 ] && set -- "$(dirname "$0")"/*.txt
out=${TMPDIR:-/tmp}/hwsaga-regress.$$
status=0

run() {
	dir=$1
	scenario=$2
	shift 2
	mkdir -p "$out/$dir" "$out/$dir.save"
	# every run gets its own save directory with the test savegames
	cp "$(dirname "$0")"/saves/* "$out/$dir.save/" 2>/dev/null
	env "$@" HWSAGA_SAVEDIR="$out/$dir.save" HWSAGA_DETERMINISTIC=1 HWSAGA_SHOTS="$out/$dir" HWSAGA_SCRIPT="$scenario" \
		SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy "$exe" "$game" >"$out/$dir.log" 2>&1
}

for scenario in "$@"; do
	name=$(basename "$scenario" .txt)
	echo "== $name"
	run "$name-orig" "$scenario" HWSAGA_NATIVE=none
	run "$name-native" "$scenario" HWSAGA_VERIFY=all HWSAGA_VERIFY_MAX=${HWSAGA_VERIFY_MAX:-50}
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
