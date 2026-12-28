#!/bin/bash
# planted.sh -- plant mistakes in a copy of this project, and see whether tools/rules.c and tools/compare.py report them. Run it in WSL; tools/selftest.sh does.
#
# The examples of tools/tests/rules can't show everything: they are code of another game, which wasn't optimised. This is about assembly, the places of
# config/proposed.csv and config/accepted.csv, the macros and registers that only some functions may use, `volatile`, the order of the functions, addresses in two halves, texts and tables.
# Each case changes one thing in the copy, runs one tool, looks for one message, and puts everything back.
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
EXE=$(sed -n 's/.*"exe": *"\([^"]*\)".*/\1/p' "$ROOT/config/game.json")
[ -f "$ROOT/orig/$EXE" ] || { echo "planted.sh: no $EXE in orig/"; exit 2; }
T=$(mktemp -d /tmp/gg-planted.XXXXXX) || exit 2
trap 'rm -rf "$T"' EXIT
mkdir -p "$T/orig" "$T/build/bin" "$T/kept" && cp -r "$ROOT/config" "$ROOT/include" "$ROOT/src" "$ROOT/tools" "$T/" && cp "$ROOT/orig/$EXE" "$T/orig/" &&
    { [ ! -d "$ROOT/build/obj" ] || cp -r "$ROOT/build/obj" "$T/build/"; } && make -s -j "${HH_JOBS:-2}" -C "$T/tools" 2>/dev/null || exit 2
cd "$T" || exit 2
LIGHT=ct/game/logic/src/light.c TIMER=common/game/timer/src/timer.c MEM=common/game/mem/src/mem.c MATHS=common/game/maths/src/vecmat.c HEADER=ct/game/naomi/inc/nlvect.h
PROPOSED=config/proposed.csv ACCEPTED=config/accepted.csv
LIST=$(grep -l "^nlLength,asm" $PROPOSED $ACCEPTED | head -1)                      # where the entries of this game stand now
bad=0 cases=0

# expect NAME PATTERN COMMAND...: the output of COMMAND must have a line that fits PATTERN, or with "none PATTERN" must not have one
expect() {
    local name=$1 want=$2 out no=; shift 2
    [ "$want" != "${want#none }" ] && no=1 && want=${want#none }
    out=$("$@" 2>&1); cases=$((cases + 1))
    if grep -q -- "$want" <<< "$out"; then found=1; else found=; fi
    if [ "$found" = "$no" ]; then
        bad=$((bad + 1)); echo "FAILED: $name: ${no:+not }wanted: $want"; grep '\[match\]\|CONSTANTS\|rror\|not in\|needs four' <<< "$out" | head -5 | cut -c1-250
    fi
}
# plant NAME FILE PERL PATTERN COMMAND...: change FILE with a perl expression first; it must change something
plant() {
    local name=$1 f=$2 change=$3; shift 3
    mkdir -p "kept/$(dirname "$f")"; cp "$f" "kept/$f"
    perl -0777 -i -pe "$change" "$f"
    if cmp -s "$f" "kept/$f"; then bad=$((bad + 1)); echo "FAILED: $name: nothing was planted in $f"; else expect "$name" "$@"; fi
    cp "kept/$f" "$f"
}
# upper ADDRESS VALUE: the upper half that the lui at ADDRESS of the original loads, or the number of an addiu
upper() {
    python3 - "orig/$EXE" "$1" "$2" <<'END'
import struct, sys
path, address, value = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
with open(path, "r+b") as f:
    d = f.read()
    table, n = struct.unpack_from("<I", d, 28)[0], struct.unpack_from("<H", d, 44)[0]
    for kind, offset, start, _p, size in (struct.unpack_from("<5I", d, table + 32 * i) for i in range(n)):
        if kind == 1 and start <= address < start + size:
            f.seek(address - start + offset)
            f.write(struct.pack("<H", value))
END
}
rules() { build/bin/rules "$@"; }
ASM='static inline void Mem_Invented(float *p)    \/\/ our name\n{\n    __asm__("lqc2 \$vf1, 0(%0)\\n sqc2 \$vf1, 0(%0)" : : "r"(p));\n}\n\n'
END='s/(void Timer_Term\(void\)\n\{\n.*?)(\n\}\n)/$1\n    '                                          # one more statement at the end of Timer_Term

expect "as it is" 'functions: 0 \[match\]' rules $LIGHT $TIMER $MEM $MATHS

echo "assembly"
plant "an invented inline function of a .c file" src/$MEM "s/(?=\/\*\n=+\nMem_UseHeap\n)/$ASM/" 'Mem_Invented: R18 \[match\]' rules $MEM
plant "assembly that C could give" src/$TIMER "$END"'__asm__("nop");$2/s' 'Timer_Term: R18 \[match\]' rules $TIMER
plant "the same on the list of proposed places" src/$TIMER "$END"'__asm__("nop");$2/s; system q(echo "Timer_Term,asm,,planted" >> config/proposed.csv)' "Timer_Term: R18 advisory.*waits for a decision" rules $TIMER
sed -i '/planted$/d' $PROPOSED
plant "a function of the header that isn't on a list" $LIST 's/nlLength,asm[^\n]*\n//' 'nlLength: R18 \[match\]' rules $HEADER
expect "the header as it is" 'none R18 \[match\]' rules $HEADER
expect "the header's assembly" ' 0 pieces with a difference' python3 tools/inline_asm.py
plant "another instruction in the header" src/$HEADER 's/vmr32\.x  vf6/vmr32.y  vf6/' ' [12] pieces with a difference' python3 tools/inline_asm.py

echo "code that gives nothing"
plant "an unread local" src/$TIMER 's/(void Timer_Term\(void\)\n\{\n)/$1    u32 other;\n\n    other = gTimer.time;    \/\/ unused\n/' 'Timer_Term: R17 \[match\] local other' rules $TIMER
plant "an empty if" src/$TIMER "$END"'if (gTimer.time) {\n    }$2/s' 'Timer_Term: R17 \[match\] empty if' rules $TIMER
for list in $PROPOSED $ACCEPTED; do
    plant "code behind a return where nothing shows it ($list)" src/$TIMER "$END"'return;    \/\/ the rest is never reached\n\n    gTimer.time = 0;$2/s; system q(echo "Timer_Term,return,,planted" >> '"$list"')' 'Timer_Term: R17 \[match\].*the same without it' rules $TIMER
    sed -i '/planted$/d' $list
    plant "an entry that nothing needs ($list)" $list 's/\z/Timer_Term,unread,i,planted\n/' "Timer_Term: R17 \[match\] $list has" rules $TIMER
    plant "an entry for a function that the game hasn't got ($list)" $list 's/\z/Timer_Invented,unread,i,planted\n/' 'needs four fields' rules $TIMER
done
plant "an empty macro that isn't on a list" src/$TIMER 's/(#include "common\.h"\n)/$1#define NOTHING() while (0) { }\n/; '"$END"'NOTHING();$2/s' 'Timer_Term: R17 \[match\] a macro that gives an empty loop' rules $TIMER
plant "a volatile local" src/$MEM 's/(void Mem_Term\(void\)\n\{\n.*?\n)    u32 lp;/$1    volatile u32 lp;    \/\/ volatile: planted/' 'Mem_Term: R17 \[match\] volatile local' rules $MEM

echo "registers, macros and volatile"
plant "a register in a function that isn't on the list" src/$TIMER "$END"'*D2_CHCR = 0;$2/s' 'Timer_Term: R17 \[match\] D2_CHCR: only the functions' rules $TIMER
plant "... and one that another function of the file may use" src/$TIMER "$END"'*T1_COUNT = 0;$2/s' 'Timer_Term: R17 \[match\] T1_COUNT: only the functions' rules $TIMER
plant "Sony's macro in such a function" src/$TIMER "$END"'ExitHandler();$2/s' 'Timer_Term: R17 \[match\] ExitHandler: only the functions' rules $TIMER
plant "... which is assembly without an entry, too" src/$TIMER "$END"'ExitHandler();$2/s' 'Timer_Term: R18 \[match\]' rules $TIMER
plant "a register by its address" src/$TIMER "$END"'*(volatile u32 *) 0x1000A000 = 0;$2/s' 'Timer_Term: R17 \[match\] volatile' rules $TIMER
plant "a macro of the file's own around a register" src/$TIMER 's/(#include "common\.h"\n)/$1#define KICK() (*D2_CHCR = 0)\n/' 'R17 \[match\] D2_CHCR outside a function' rules $TIMER
plant "a volatile variable with a note that isn't on the list" src/$TIMER 's/\nsTimer gTimer;/\nvolatile sTimer gTimer;    \/\/ volatile: planted/' 'R17 \[match\] volatile gTimer: config' rules $TIMER
ARROW=ct/game/logic/src/ps2_objalpha.c                                            # Ps2_ObjPutAlphaArrow has a local that nothing uses, and an entry for it
expect "a local that nothing uses, with its entry" 'R17 advisory local v that nothing uses: accepted' rules $ARROW
plant "... and without the entry" $ACCEPTED 's/Ps2_ObjPutAlphaArrow,unread,v,[^\n]*\n//' 'Ps2_ObjPutAlphaArrow: R17 \[match\] unused local v' rules $ARROW
plant "... and without a comment that says so" src/$ARROW 's/(sVec3 v;\s*\/\/ our name)[^\n]*/$1/' 'Ps2_ObjPutAlphaArrow: R17 \[match\] unused local v.*needs a comment' rules $ARROW
plant "... and declared together with another" src/$ARROW 's/sVec3 pos;[^\n]*\n(.*?)sVec3 v;/$1sVec3 pos, v;/s' 'Ps2_ObjPutAlphaArrow: R17 \[match\] unused local v.*of its own' rules $ARROW
cp src/$TIMER kept/unused.c
perl -0777 -i -pe 's/(void Timer_Term\(void\)\n\{\n)/$1    u32 other;    \/\/ not used\n\n/' src/$TIMER
expect "an unused local without an entry" 'Timer_Term: R17 \[match\] unused local other' rules $TIMER
plant "... and with one, but the instructions are the same without it" $ACCEPTED 's/\z/Timer_Term,unread,other,planted\n/' 'Timer_Term: R17 \[match\].*the same without it' rules $TIMER
cp kept/unused.c src/$TIMER
plant "an entry whose name its function doesn't use" $ACCEPTED 's/\z/Timer_Term,uses,D2_CHCR,planted\n/' "Timer_Term: R17 \[match\] $ACCEPTED has D2_CHCR" rules $TIMER
plant "an entry that names the file, too" $ACCEPTED 's/\z/common\/game\/timer\/src\/timer.c:Timer_Term,unread,i,planted\n/' "Timer_Term: R17 \[match\] $ACCEPTED has" rules $TIMER
plant "... and the wrong one" $ACCEPTED 's/\z/common\/game\/mem\/src\/mem.c:Timer_Term,unread,i,planted\n/' 'needs four fields' rules $TIMER
expect "the registers of a function on the list" 'none R17 \[match\]' rules $TIMER
plant "... without its entry" $LIST 's/Timer_Init,uses[^\n]*\n//' 'Timer_Init: R17 \[match\] T1_COUNT: only the functions' rules $TIMER
expect "a function with registers matches" 'MATCH .*Timer_Init' build/bin/match Timer_Init

echo "order, addresses, texts and tables"
plant "two functions in the wrong order" src/$LIGHT 's/(\/\*\n=+\nSetFadeColorBaseMulti\n.*?\n\}\n)\n(\/\*\n=+\nSetFadeColorOffsetMulti\n.*?\n\}\n)/$2\n$1/s' 'SetFadeColorBaseMulti: R15 .*stands after SetFadeColorOffsetMulti' rules $LIGHT
for tool in "python3 tools/compare.py" "build/bin/match Mem_Init"; do
    expect "an address in two halves: $tool" 'MATCH .*Mem_Init$' $tool
    upper 1823B8 39
    expect "the upper half of another address: $tool" 'DIFFERS.*Mem_Init ' $tool
    upper 1823B8 38
done
expect "put back" 'none DIFFERS' python3 tools/compare.py
for tool in "python3 tools/compare.py" "build/bin/match $MEM"; do
    plant "a letter of a text: $tool" src/$MEM 's/Used Bytes %10d/Used bytes %10d/' 'DIFFERS.*Mem_LogHeap' $tool
done
for tool in "python3 tools/compare.py" "build/bin/match $TIMER"; do
    plant "the last place of a float: $tool" src/$TIMER 's/15734\.25f/15734.26f/' 'DIFFERS.*Timer_Init' $tool
done
for tool in "python3 tools/compare.py" "build/bin/match $LIGHT"; do
    plant "a member of the same type: $tool" src/$LIGHT 's/light_vec\.y = nlFastSin\(x\);/light_vec.x = nlFastSin(x);/' 'DIFFERS.*SetLight ' $tool
    plant "a variable with another value: $tool" src/$LIGHT 's/light_ambience = 0\.65f/light_ambience = 0.66f/' '\(VALUE\|DECLARE\).*light_ambience' $tool
done
for tool in "python3 tools/compare.py" "build/bin/match $MATHS"; do
    plant "a number in a table: $tool" src/$MATHS 's/(sMat22 gIdentity22 = \{ 1\.0f, )0\.0f/${1}1.0f/' '\(DECLARE\|VALUE\|DIFFERS\).*gIdentity22' $tool
done
plant "a second declaration in a file that isn't on the list" src/ct/game/logic/src/pfont.c 's/#include "common.h"\n/#include "common.h"\n\nextern Uint16 *ad[];\n/' 'R2 \[match\] extern of ad outside' build/bin/rules pfont.c
plant "another variable declared in the file that is" src/ct/game/logic/src/nd_pack.c 's/extern Uint16 \*ad\[\];/extern Uint16 *ad[];\nextern Uint16 *ac[];/' 'R2 \[match\] extern of ac outside' build/bin/rules nd_pack.c
plant "a table is too short, whose length globals.h doesn't give" src/ct/game/logic/src/nd_sprite_adv.c 's/, 112 \};/ };/' '\(VALUE\|DECLARE\).*Title_Tbl' build/bin/match nd_sprite_adv.c
plant "a variable is missing that nothing uses" src/common/game/sound/src/Snd_EE_stream.c 's/\nsSndSample gSample;[^\n]*\n/\n/' 'DECLARE.*gSample' python3 tools/compare.py
plant "a variable without its value, which only match reports" src/$LIGHT 's/base_b = 1\.0f;/base_b;/' '\(VALUE\|DECLARE\).*base_b' build/bin/match $LIGHT
PACKM=ct/game/logic/src/packm.c
plant "a text less in the code that is left only by its texts" src/$PACKM 's/sprPFRE\.BIN/sprXFRE.BIN/' 'PAL_SettingLoop: R17 \[match\].*sprPFRE' rules $PACKM
plant "... and without the comment that says so" src/$PACKM 's/return;\n\n    \/\/ This part/return;\n\n    \/\/ That part/; s/is never reached\. /is left. /' 'PAL_SettingLoop: R17 \[match\].*needs a comment' rules $PACKM
plant "the code behind the return is missing" src/$PACKM 's/    return;\n\n    \/\/ This part.*?\n\}/}/s' 'CONSTANTS.*packm' python3 tools/compare.py
echo "$cases planted cases, $bad not as expected"
[ $bad = 0 ]
