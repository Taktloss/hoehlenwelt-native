#!/bin/sh
# Full check of hand rewrites: every tests/*.txt three times through
# tools/bisect_run.sh (VERIFY=all MAX=50 = the regress check, plain, and
# VERIFY=the new functions MAX=1000). The scenarios run in parallel (JOBS,
# default: number of CPUs); prints calls/verified per function. Then
# tools/countcheck.py: the all-native run takes the original's path.
#   tools/fullver.sh FN1,FN2,...     (TMPDIR: where the runs go)
# NATIVE=SPEC: the native spec of the targeted run, e.g. -Parent for
# functions nested in Parent (not verified there): Parent runs the original.
# MUSIC=n: the runs with that music type (HWSAGA_MUSIC: 1 AdLib, 2 General
# MIDI; the default is CD audio), in their own directory under TMPDIR.
# Do not rebuild build/hwsaga while it runs.
cd "$(dirname "$0")/.." || exit 1
B=${TMPDIR:-/tmp}
if [ -n "${MUSIC:-}" ] && [ "${2:-}" != "--one" ]; then
	B=$B/music$MUSIC
	mkdir -p "$B"
	export HWSAGA_MUSIC=$MUSIC TMPDIR=$B
fi
FNS=$1
export FNS B NATIVE
if [ "${2:-}" = "--one" ]; then # one scenario (called through xargs)
	t=$3
	run() { # SPEC VAR=VALUE...: result line, log path
		spec=$1
		shift
		o=$(tools/bisect_run.sh "$t" "$spec" "$@" 2>&1)
		log=$(echo "$o" | tail -1 | cut -d' ' -f2)
		echo "$o" | tail -2 | head -1
		echo "$log"
	}
	a=$(run all HWSAGA_VERIFY=all HWSAGA_VERIFY_MAX=50)
	b=$(run all X=1)
	c=$(run "${NATIVE:-all}" HWSAGA_VERIFY="$FNS" HWSAGA_VERIFY_MAX=1000)
	la=$(echo "$a" | tail -1)
	lc=$(echo "$c" | tail -1)
	ma=$(grep -c "mismatches [1-9]" "$la")
	mc=$(grep -c "mismatches [1-9]" "$lc")
	calls=$(grep -E "^\[hw\]   ($(echo "$FNS" | tr ',' '|')) " "$lc" | awk '{printf "%s:%s/%s ", $2, $4, $6}')
	echo "$t: $(echo "$a" | head -1) / $(echo "$b" | head -1) / $(echo "$c" | head -1)  mism $ma $mc  $calls"
	for l in "$la" "$(echo "$b" | tail -1)" "$lc"; do
		rm -rf "$(dirname "$l")"
	done
	exit 0
fi
# the reference runs first (bisect_run.sh makes them once per scenario)
ls tests/*.txt | xargs -P "${JOBS:-$(nproc)}" -I{} "$0" "$FNS" --one {} >"$B/fullver.$$" 2>&1
sort "$B/fullver.$$"
# all-native takes the same path as the original (rooms, actions, dialogues)
python3 -I tools/countcheck.py >"$B/countcheck.$$" 2>&1
grep -v "same$\|^OK" "$B/countcheck.$$"
if grep -v "same / same / same  mism 0 0" "$B/fullver.$$" >/dev/null || ! grep -q "^OK" "$B/countcheck.$$"; then
	echo FAILED
else
	echo OK
fi
rm -f "$B/fullver.$$" "$B/countcheck.$$"
