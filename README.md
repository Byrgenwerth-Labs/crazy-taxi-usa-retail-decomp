<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/banner-dark.svg">
  <img src="docs/readme/banner-light.svg" alt="Crazy Taxi. USA, as it was sold. Its records were left behind. With the share of its functions and code matched so far." width="100%">
</picture>

<div align="center">

*A byte-matching decompilation of Crazy Taxi*<br>
*(PlayStation 2, USA): C that the original compiler turns back*<br>
*into the game's own instructions, function by function.*

</div>

<div align="center">

<sub>[status](docs/status.svg) &nbsp;·&nbsp; [what the code revealed](NOTES.md) &nbsp;·&nbsp; [which C gives which code](docs/idioms.md) &nbsp;·&nbsp; [the source rules](AGENTS.md)</sub>

</div>

<br>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-how-it-works-dark.svg">
  <img src="docs/readme/heading-how-it-works-light.svg" alt="How it works" width="100%">
</picture>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/how-it-works-dark.svg">
  <img src="docs/readme/how-it-works-light.svg" alt="The source in src/ is compiled again with the original compiler and options, and compared with the original, function by function." width="100%">
</picture>

A byte-matching decompilation of **Crazy Taxi** for the PlayStation 2, in the USA version from the shop (`SLUS_202.02`). It is C, and optimised.

It builds on the finished [decompilation of the build of 8 April 2001](https://github.com/Byrgenwerth-Labs/crazy-taxi-usa-decomp), an earlier state of the same source whose executable still has all debug info. The version from the shop has lost most of that, but not the names of its functions and variables. So the names, addresses, code and data come from this game, and types, prototypes and locals from the older build's records.

**2,012 of 2,017 functions compile to the original's bytes:** 656,884 of 659,744 bytes (99.57 %). 1,837 of them are the older build's source as it was, 158 are changed, 15 are new, and 2 are open there. Five functions (2,860 bytes) are open, all of them in the older build's decompilation, too. Their best versions stand in `notes/open/`:

<details>
<summary><b>The open functions</b></summary>

| Open function | File | Differs in | What |
|---|---|---|---|
| read_usbkeyboard | `common/game/inp/src/inp.c` | 6 of 34 instructions | their order |
| Result_Passenger_Put | `ct/game/logic/src/nd_result.c` | 3 of 230 | an address that the original loads once more |
| getNearCourseIndex | `ct/game/logic/src/goi_packs.c` | 8 of 215 | an address that goes through another register at the end of a loop |
| Sound_Execute | `ct/game/logic/src/rin_SoundMan.c` | 15 of 73 | two addresses that ours loads too early |
| SplitConstruct | `common/game/rdr/src/rdr_shape.c` | 0 of 163, in a natural form 61 | it only matches with a jump into a loop that never repeats, which nobody would have written |

</details>

NOTES.md says what has changed between the two versions, where the records come from, how the compiler was found, and which odd forms the source has and why.

<a id="setup"></a>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-setup-dark.svg">
  <img src="docs/readme/heading-setup-light.svg" alt="Setup" width="100%">
</picture>

1. Put two executables into `orig/`:

   | File | What | Bytes | SHA-1 |
   |---|---|---|---|
   | `orig/SLUS_202.02` | the version from the shop | 4,944,537 | `fab54b6ffe5f58d67358c2111cd437226e26f299` |
   | `orig/2001-04-08/SLUS_202.02` | the build of 2001-04-08, for its debug records | 8,816,844 | `ba97de47c251c53c248ba571ba097769d9586a99` |

2. Unpack these three compilers into folders of their names under one folder in WSL, and enter it as "compilers" in `config/toolchain.json`, or set `HH_COMPILERS` in both Windows and WSL:

   | File | SHA-1 |
   |---|---|
   | `ee-gcc2.9-991111b/lib/gcc-lib/ee/2.9-ee-991111/cc1.exe`, SN's compiler | `401245d4d6e54dd8028ee7e799ca97e3d8de18a1` |
   | `ee-gcc2.9-991111/ee/bin/as`, Sony's assembler | `97bacf4d891313c7aa696215d1c3cab11ed74c78` |
   | `ee-gcc2.9-991111a/bin/ee-gcc`, Sony's, only as the preprocessor | `df20c0ccd691b54780edfd9c51c836d3b7deb0cc` |

   SN's program is a Windows one and runs through WSL as it is. The scripts are written for Windows; plain Linux isn't tested.
3. Build the C tools with the host `gcc` in WSL, `wsl.exe -e make -C tools`. They go to `build/bin/`. Then lay the older build's records over this game:

   ```
   wsl.exe -e build/bin/borrow orig/2001-04-08/SLUS_202.02 orig/SLUS_202.02 orig/SLUS_202.02.debug
   ```

   The result has the bytes of the version from the shop and a debug section of its own. All tools read it. It must end with `0 functions and statics without a record`.
4. `python tools/extract.py`, then `python tools/build.py --types`: all 4,047 layout checks must pass.
5. `python tools/compare.py` must say `2012 of 2017 functions match (656,884 of 659,744 bytes, 99.57%)` and end with exit code 0, and `wsl.exe -e build/bin/rules` must report 0 [match] findings. The five functions that are missing are no error; one that differs is.

You need Python 3.9 or later. `pip install capstone` adds instruction text to the listings.

<a id="working-on-a-function"></a>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-working-dark.svg">
  <img src="docs/readme/heading-working-light.svg" alt="Working on a function" width="100%">
</picture>

```
python tools/show.py Mem_Malloc                 # instructions with source lines, inlined functions, variables with registers (where the records come from: below)
python tools/show.py light.c                    # a file's functions, in order
python tools/texts.py Mem_Log                   # the texts that a function, or a file, uses
python tools/compare.py --todo 20               # the smallest functions still to do
python tools/compare.py                         # the gate: build what changed and compare everything
python tools/records.py mem.c                   # variables and blocks in the debug info, ours against the original's (no file: all of src/)
python tools/inline_asm.py                      # the assembly of the headers against every place of the original
python tools/inlines.py                         # which inline function stands on which lines of a header
```

The C tools run in WSL. From PowerShell, put `wsl.exe -e` in front:

```
build/bin/match Mem_Malloc                      # compile, compare, and show what differs by statement (-a: every instruction)
build/bin/match light.c                         # one line for each function in the file
build/bin/draft light.c                         # the variables at the top of a file, with their values
build/bin/near SetFadeColorBaseMulti            # near-twins in this game
build/bin/rules                                 # check src/ against the source rules (exit code 1: a [match] rule is broken)
```

- Below a MATCH, `structure:` means that the bytes are right but the records of the lines suggest another form of source. In optimised code many of these lines come from inlined functions and mean nothing.
- `CONSTANTS`, `ORDER`, `VALUE` and `DECLARE` lines are about the constants and variables of a file as a whole. They count.
- To use another source folder: `match -s DIR`; `HH_SRC` for `near` and `rules`; `HH_SRC` and `HH_BUILD` for `compare.py`. `HH_JOBS` limits the parallel jobs.

A function counts as matched when its length and every instruction are identical, every address points at the same function, variable or constant as in the original, and it declares the same static variables. It must also pass the [match] rules (`rules`); until then it stands in `notes/open/`, not in `src/`.

<table>
<tr>
<td>
<details>
<summary><b>The progress map</b></summary>

<img src="docs/status.svg" alt="Progress map" width="780">

<sub>Left: every function in address order; green is matched, yellow-green is open. Right: every source file, sized by its functions, filled from the bottom with its matched share. `python tools/status_chart.py` redraws it from `config/functions.csv` and `notes/open/`. `python tools/progress_report.py FILE` writes an objdiff report for [ByteMatch](https://bytematch.dev); it counts every function, the libraries included.</sub>

<!-- status:figures -->2,012 of 2,017 functions matched (99.75%), 656,884 of 659,744 bytes (99.57%).

<!-- whole:figures -->With the libraries that the program contains: 2,509 of 2,663 functions (94.22%), 758,860 of 793,212 bytes (95.67%). [ByteMatch](https://bytematch.dev/Byrgenwerth-Labs/crazy-taxi-usa-retail-decomp) shows these.

<!-- linked:figures -->Linked: 96 of 123 files, 421,184 of 659,744 bytes (63.84%), come out of the linker as they are in the original, with their constants and variables. [`config/linked.csv`](config/linked.csv) says why the others don't yet: a function is open, or variables stand in another order. `python tools/link.py --write` repeats it, after `tools/compare.py`. What this project doesn't have is known to the linker only by its address.

</details>
<details>
<summary><b>What is missing</b></summary>

The map and the first line of figures count the code of `src/`: 659,744 of the 894,024 bytes of code in the executable (74%). The rest isn't here:

| What | Functions | Bytes | |
|---|---|---|---|
| Libraries that come with the tools: Sony's, the C library, GCC's | 114 | 21,280 | part of every PS2 game |
| Without a name: the space between functions, and small pieces of the libraries |  | 4,640 |  |

The programs for the vector units, 94,960 bytes, are here: 7 files in [`vu/`](vu), in the language of Sony's assembler. `python tools/vu.py check orig/SLUS_202.02.debug vu` compares them with the original, and all are identical. The figures don't count them.

More of the program's code is in [`named/`](named), compared by the functions' names alone, because it has no debug info or isn't the studio's: those parts of Sony's libraries, of the C library (newlib) and of GCC's own functions that are solved in one of these projects and have exactly the same instructions here (`named/shared/`). Of its 532 functions 497 match (101,976 bytes), with everything they refer to; 35 still differ. `python tools/named.py` compiles and compares them, and [`config/named.csv`](config/named.csv) lists each with its state. These are first versions; the names of types, members, parameters and of some files are ours. The map doesn't count them; the figures with the libraries do. newlib and GCC's library are other people's work under their own licences: `named/shared/newlib/COPYING.NEWLIB`, `named/shared/newlib/COPYING.GCC` and the heads of the files.

[`config/left_out.csv`](config/left_out.csv) names every function of it.

**Before any code is left out of this project, for whatever reason, the project's owner has to be asked.** That goes for people and for AI agents alike.

</details>
<details>
<summary><b>What counts</b></summary>

2,017 functions, 659,744 bytes, in 123 C files, and 12 files with only variables: all of the game's own code. GCC's library, newlib, Sony's and CRI's libraries are not among them; `named/` has a part of these. The programs of the vector units are in `vu/`.

</details>
<details>
<summary><b>Compiler</b></summary>

| | |
|---|---|
| Compiler | SN Systems ProDG for PS2, `ee-gcc 2.9-991111b` (`cc1.exe`), C |
| Assembler | Sony's `as` of 2.9-ee-991111 |
| Preprocessor | Sony's `2.9-ee-991111a` |
| Flags | `-O2 -g -G8 -ffast-math -fno-common` for all files, assembler `-g -G8` |

</details>
<details>
<summary><b>Layout</b></summary>

| Path | |
|---|---|
| `src/` | the decompiled C and the headers with inline functions, in the original's folders: `src/` is its `C:\dev\` |
| `include/types.h`, `functions.h`, `globals.h`, `colli_index.h` | generated from the debug records; don't edit |
| `include/library.h` | what the game uses of other people's libraries: functions, registers and values. Written by hand |
| `include/names.h` | names of ours for numbers that several files use |
| `config/functions.csv`, `files.csv`, `headers.csv`, `header_lines.csv`, `variables.csv`, `symbols.csv` | generated by `extract.py` |
| `config/inlines.csv` | which inline function stands on which lines of a header; `tools/inlines.py` checks it against the functions that match |
| `config/accepted.csv`, `proposed.csv` | places with odd forms: those that are accepted, function by function, and those that wait for a decision |
| `config/new_records.csv`, `new_types.csv` | the functions, variables and types that only this version has, or has in another form: written by hand, in the notation of the debug info |
| `config/record_source.csv` | written by `borrow`: which files have records of their own, and which functions have changed since the older build |
| `config/toolchain.json` | compiler, flags, the original's folders, the encoding |
| `docs/idioms.md` | which C gives which instructions. The first section is about this game |
| `notes/open/` | the best version of each function that isn't in `src/`, `NAME.c` |
| `NOTES.md` | what is known about the game and the compiler, and what is open |
| `AGENTS.md` | the source rules |

</details>
<details>
<summary><b>Is the comparison to be trusted?</b></summary>

There are two comparers, `tools/compare.py` and `build/bin/match`, written apart from each other. They need no debug records: they go by the symbols, the code and the data of this game. Two programs test them; run `tools/compare.py` first:

```
python tools/tests/pairtest.py                  # change addresses in the matching functions of the original, one at a time
wsl.exe -e build/bin/mutate -s src              # plant mistakes in the source: about 4,700 in a minute. Exit code 1: some changes still match
```

NOTES.md, "Tests of the tools", says what came out: every change that makes a difference was noticed.

The tools are those of the [older build's project](https://github.com/Byrgenwerth-Labs/crazy-taxi-usa-decomp). New here are `tools/borrow.c` and what the tools say about the origin of the records.

The tools have tests of their own: `bash tools/selftest.sh FOLDER`, in WSL, where FOLDER is that of Hard Hitter Tennis's decompilation. They need that game's executable in its `orig/`, and its compiler, `ee-gcc2.96`, beside this game's.

</details>
<details>
<summary><b>Credits</b></summary>

The tools come from the earlier projects of the same series, [Hard Hitter Tennis](https://github.com/Byrgenwerth-Labs/hard-hitter-tennis-decomp) first. The mathematics was found with the source of [XGIII](https://github.com/Byrgenwerth-Labs/xgiii-usa-decomp), and the names of the sound driver's commands with that of Alias.

</details>
<details>
<summary><b>Licence</b></summary>

The project's own work is dedicated to the public domain under [CC0 1.0](LICENSE). That isn't every file: [LICENSE](LICENSE) names what it doesn't cover, among it code and libraries by others, which keep their own licences (some the GNU General Public License), the pictures of this page, and the game itself.

</details>
<details>
<summary><b>Disclaimer</b></summary>

No executable, picture, sound or other file of the game is in this repository, and neither is a compiler. You need your own copies of the game. The texts and tables that stand in the code are here, because the source doesn't match without them. They belong to their owners.
This is an unofficial project, not connected with the game's developers or publishers.

Rights holders who have a concern about this repository can write to the e-mail address on
[the organization's GitHub profile](https://github.com/Byrgenwerth-Labs).

</details>
</td>
</tr>
</table>
