#!/bin/sh
# Print the disassembly of one function from re/hw.asm.
#   tools/fn.sh SEG:OFF [path/to/hw.asm]
asm=${2:-$(dirname "$0")/../../re/hw.asm}
awk -v A="  $1 " 'index($0,A)==1{p=1} p&&/^[A-Za-z_0-9]+ proc/{exit} p&&/^; -----/{exit} p' "$asm"
