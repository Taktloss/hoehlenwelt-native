#!/bin/sh
# Full check of hand rewrites: every tests/*.txt three times through
# tools/bisect_run.sh (VERIFY=all MAX=50, plain, VERIFY=the new functions
# MAX=1000), then tests/regress.sh. Prints calls/verified per function.
#   tools/fullver.sh FN1,FN2,...     (TMPDIR: where the runs go)
# Run only one at a time and do not rebuild meanwhile.
cd "$(dirname "$0")/.." || exit 1
B=${TMPDIR:-/tmp}
FNS=$1
rm -rf "$B"/hwsaga-bisect.*
for t in tests/*.txt; do
	a=$(tools/bisect_run.sh "$t" all HWSAGA_VERIFY=all HWSAGA_VERIFY_MAX=50 2>&1)
	ma=$(grep -c "mismatches [1-9]" "$(echo "$a" | tail -1 | cut -d' ' -f2)")
	b=$(tools/bisect_run.sh "$t" all 2>&1 | tail -2 | head -1)
	c=$(tools/bisect_run.sh "$t" all HWSAGA_VERIFY="$FNS" HWSAGA_VERIFY_MAX=1000 2>&1)
	lc=$(echo "$c" | tail -1 | cut -d' ' -f2)
	mc=$(grep -c "mismatches [1-9]" "$lc")
	calls=$(grep -E "^\[hw\]   ($(echo "$FNS" | tr ',' '|')) " "$lc" | awk '{printf "%s:%s/%s ", $2, $4, $6}')
	echo "$t: $(echo "$a" | tail -2 | head -1) / $b / $(echo "$c" | tail -2 | head -1)  mism $ma $mc  $calls"
	rm -rf "$B"/hwsaga-bisect.*
done
tests/regress.sh build/hwsaga ../HW.CUE 2>&1 | tail -1
