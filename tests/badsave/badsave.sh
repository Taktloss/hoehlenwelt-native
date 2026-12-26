#!/bin/sh
# Damaged saves: cut short, empty and full of zeros. The game must refuse to
# load them, go on, and be able to save over them. (Not part of regress.sh:
# the original ends with runtime error 100.)
#
#   tests/badsave/badsave.sh BUILD/hwsaga /path/to/HW.CUE
set -u
exe=$1
game=$2
here=$(dirname "$0")
out=$(mktemp -d)
status=0

run() {
	HWSAGA_SAVEDIR="$out/$1" HWSAGA_DETERMINISTIC=1 HWSAGA_SHOTS="$out/$1.shots" HWSAGA_SCRIPT="$here/badsave.txt" \
		SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy "$exe" "$game" >"$out/$1.log" 2>&1
	echo $? >"$out/$1.rc"
}

for kind in short empty zero; do
	mkdir -p "$out/$kind" "$out/$kind.shots"
	case $kind in
	short) head -c 9000 "$here/../saves/SAVE.002" ;;
	empty) : ;;
	zero) head -c 19746 /dev/zero ;;
	esac >"$out/$kind/SAVE.002"
	run $kind &
done
wait

for kind in short empty zero; do
	if [ "$(cat "$out/$kind.rc")" = 0 ] && grep -q "Spielstand ist besch" "$out/$kind.log" &&
		[ "$(wc -c <"$out/$kind/SAVE.002")" -eq 19746 ] && [ "$(head -c 3 "$out/$kind/SAVE.002" | tail -c 2)" = ab ]; then
		echo "$kind: ok"
	else
		echo "$kind: FAILED"
		tail -5 "$out/$kind.log"
		status=1
	fi
done
rm -rf "$out"
exit $status
