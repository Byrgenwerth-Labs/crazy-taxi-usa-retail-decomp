# What is known about this game

What is said here is about the USA version from the shop, `SLUS_202.02`. "The older build" is that of 2001-04-08, whose decompilation is finished: [crazy-taxi-usa-decomp](https://github.com/lemiur/crazy-taxi-usa-decomp). What is the same in both is said there, and only named here.

## State

**2,012 of 2,017 functions match** (656,884 of 659,744 bytes, 99.57 %) and have no [match] finding. Five are open, 2,860 bytes, and all five are open in the older build as well, with the same differences. `notes/open/` has the best version of each and what was tried:

| open function | file | differs in | what |
|---|---|---|---|
| read_usbkeyboard | inp.c | 6 of 34 instructions | their order |
| Result_Passenger_Put | nd_result.c | 3 of 230 | an address that is loaded once more |
| getNearCourseIndex | goi_packs.c | 8 of 215 | ours loads a table's address into another register and copies it. What decides that is a line of the next loop, whose form isn't known |
| Sound_Execute | rin_SoundMan.c | 15 of 73 | two addresses that are loaded too early. Without the scheduler's step between blocks the source matches, but what kept the compiler from it isn't known |
| SplitConstruct | rdr_shape.c | 0 of 163, in a natural form 61 | a jump into a loop that never repeats, which nobody would have written |

Two functions that are open in the older build's project are solved here. Their code is the same in both builds but for addresses, so these forms should fit there, too:

- **parentMain** (nd_people.c): `int m_bit = 0;`. Nothing reads this value, but the compiler uses the zero for the test in front of the first loop, and so three other registers find their places (`Uint32 manage_bitno = 0;` would do the same; that variable gets its zero further down, so `m_bit` is the likelier one). And `bw_dis` is the distance behind the taxi, 1200, not the result of nlLength: the records have it in $f0, where that number is loaded.
- **Rdr_SkinConstruct** (rdr_skin.c): a pointer of the right type to the entry, `pTriList = (sRdrVUSkinTriList *) pWithinUpk;`, instead of a cast at each place. The compiler then loads `count` twice, as the original does.

## Where the records come from

The executable has the names, addresses and sizes of all functions and variables, static ones, too, and to which file each belongs (`.symtab`, and the file descriptors of `.mdebug`). Records with types, lines and locals it has only for eight files; the rest was compiled without `-g`.

| records | files | functions |
|---|---|---|
| **its own:** FM.c, mathtrig.c, crunch.c, timer.c, nlmath.c, jis.c, ldimage.c | 7 | 100 |
| the older build's, laid over this game | 128 | 1,917 |

- `tools/borrow.c` gives each record of the older build the address of the same function or variable of the same file here. Where the code is the same, and that is so in 1,867 of the 2,002 functions that both have, everything holds: lines, blocks, locals and registers. In the other 135 the lines and blocks are laid along the instructions that both have, and are hints only. `tools/show.py` says so above such a listing, `tools/records.py` doesn't judge them, `tools/inlines.py` leaves them out, and `match` gives no `structure:` line for them. `config/record_source.csv` lists them.
- The eighth file with records of its own has no functions (ps2_stream.c, by its place); they aren't used.
- **All 394 named types that both have recorded are the same.** What differs in the others can only be seen in the code. Two things were found: the renderer's structure sRdr has a member more, at a place that was free before (`linesOn`, 0x122DC), and the lists of picture numbers are longer. `config/new_types.csv` has both, with their proof.
- The 15 new functions and 281 new variables stand in `config/new_records.csv`. Their names are the original's; the types, and the names of the parameters, are ours, from the code. PlaySega, PlayAcclaim and Rdr_AlphaAllItems have a parameter that they didn't have.

## Differences from the build of 2001-04-08

2,017 functions instead of 2,005. The files are the same, and so is the order of what stands in them. 15 functions are new, 3 are gone, 135 have other code. This is what the version from the shop has changed:

**Languages.** The menus are ready for five languages instead of two.
- menu.c has about 260 tables more: every list of texts and pictures in French, German and Spanish. deviceAssignPad_Tbl, HowToSelect_Tbl, BoxRule_Tbl and BoxAdvice_Tbl have an entry for each language.
- The language menu has its pictures now, and four languages to choose from; the fifth line of its table stands outside of the picture. But CheckLanguage, which the menu calls with the choice, accepts only Japanese and English, the function ChangeTables that would change the tables is empty, and GetLanguageNo gives 0 or 1.
- The pictures of the titles exist in German, French and Spanish (`sprites\sprTGER.all` and so on). Ps2_LoadTitles puts them into the memory of the lines, and Ps2_UnloadTitles gives it back; no line is drawn meanwhile.
- gdc_SpriteSetInit loads the pictures of the language again when that has changed.
- The font has nine European letters, codes 1 to 9, from a picture of their own (pfPutc).
- Distances are in yards in English (PutLandmark, pfCrazyBoxRecordDistPut, Put_JumpDistance, The_Rule_of_SKI), though the number stays the same in all but the first. The speed is in miles per hour, and is converted (exec_CarMain).

- The text for the bicycle that one can win exists in five languages (YouGotBikeFunc), and so does the title of the page for the controller. In the window with the player's name it is only put in for Japanese and English (NameEntryReadyFunc).

**Memory card.** Whether the card is still there is asked more often: in buIsExistFile after each step (PS2_CheckStatus_IsExistFile), and in SaveBackupFunc right before saving. If it was changed meanwhile, nothing is saved, and another window comes.

**Loading.** The demonstration has no pictures of the game or of a language, and the course gets their room. The message NOW LOADING has an orange background, and is left out the second time (GameLoadAll).

**Pictures.** The common set has 140 pictures instead of 122, and those of the menus, the advertising and the game begin 60 later, so nearly all numbers of pictures are others. The screen with the results has moved up by 7 to 16 lines.

**Controls and menus.** A line with the buttons (choose, confirm, cancel) stands at the lower edge instead of the older help. pdVibStart gives 50 instead of 36 for each step of power, and four patterns get more.

**Films.** PlaySega and PlayAcclaim can be ended with Start and say whether they were. InitSys plays both at the start, and exec_Sega again whenever the demonstration comes round. The films lie in one packed file, `main\mpegNTSC.all`, and the course's collision data, which lies in the same block as the course and the films now (CT_MainInit), goes for them: InitSys unloads it, a negative gColLoaded says that it is gone, and gdc_CourseLoadAll loads it again.

**Sound.** The music fades out in the last three seconds of a song, and the next one follows: the older build asked for a time that never came. The new Snd_StreamGetTimeRemaining asks the driver. Effects have 90 % of their volume. While the game stands still no sound is ordered, songs are silent, and no voice begins on the second port. Songs aren't repeated any more. When the taxi changes to the bicycle or back, the sources of the old engine are removed first (nlsndIcsControl). Voice_Clear, which silenced the voices, is empty.

**Drawing.**
- The credits show the replay in the left half, in brown and with a trail of the frames before, and the list in the black right half (ps2_MoveScreen, ps2_BlurInPreviousFrame, ps2_DrawRect). They run in every other frame.
- The game's camera turns around Z, X and Y in this order, not X, Y and Z (`Mat33_SetRotZXY`, in all functions that draw through the layer of the arcade board).
- Rdr_SetupCamera and Rdr_SetupCameraAngle ask whether the picture is NTSC, and make it 15 % lower then. The older build set the mode instead of asking for it, and made it 5 % lower always.
- See-through shapes are drawn in two rounds, before and after the shadows, as the others are, and one more than 128 is left out instead of being written behind the list. The light of the trains (`CZ_train_light.shp`) comes first.
- The shadow of the taxi is drawn after those of the buildings, and the GS's cache for textures is emptied before the marks are copied. At one place of the arcade version's course and in Crazy Parking, moving shadows are left out that lie more than 2 above the camera (gNoHighShadows). The bodies of all taxis get their normals worked out anew, not only the first one's.
- isNotShadow has a list of 180 objects on which no shadow falls instead of 30.
- Lines can be drawn twice, side by side, and can be added to the picture instead of covering it (Rdr_PrimLineThick, Rdr_PrimAdd, Rdr_PrimDefault). The sparks are such lines, and each end of one is seen from where the camera stood at that time.
- Fog has a least and a greatest value (Rdr_VUStripShape). The vector unit's program takes them from the first two numbers at gRdr_Fog; in the older build it had 0 and 255 in itself, and the distance where the fog begins stood in the first. What shines gets as much light from all sides as the rest, not half of it, and the coins and a few other things (0x40 in their rdrFlags) get two and a half times as much.
- A sprite can show the picture that is being drawn as well as the one before (TEXTURE_THIS_FRAME, TEXTURE_LAST_FRAME), and lies 32 lines lower in it, because the picture is shown higher.
- The arrow to the target has functions of its own, which get its place in front of the camera instead of taking it from the matrix (nlObjPutArrow, Ps2_ObjPutAlphaArrow).
- The killer whale is drawn: Grampus_Execute loads its skeleton, skin and movement, which the older build didn't.
- There is room for 2 bodies with a skin in a frame instead of 128, and they get no light any more (Rdr_VUSkin).
- The picture is shown 16 lines higher.

**Replays** are put right at certain frames: replayChangeControl turns the taxi a little then (advFudgeAC, advFudgeOrig).

**Memory.** Mem_NewHeap gets its block from malloc and says when there is none. The renderer has room for 640 shapes in a frame instead of 512, and 22 packets of triangles instead of 57; the lines of two frames stand in one block.

**What only helped the programmers is gone or empty:** Err_AssertFail and Rdr_FntPrintf do nothing, DebugInfo writes no version, and nothing prepares the font for it. main doesn't call ProcessInput, and GetCollision writes nothing about its failures. FileRead, FileProcess and FileGetState (gd_pack.c) are gone.

**The compiler was called without `-g`** for all but eight files. That changes no instruction.

## What the executable holds

The game's own code is what was compiled in `C:\dev\ct\game\main`: 135 C files, 123 of them with functions, 2,017 functions and 659,744 bytes.

| folder | files | functions | bytes |
|---|---|---|---|
| `ct/game/logic/src`, the game | 79 | 1,267 | 478,148 |
| `ct/game/main/src` | 1 | 31 | 9,116 |
| `ct/game/naomi/src`, `ct/game/shinobi/src`: the arcade board's libraries, made anew | 9 | 306 | 36,900 |
| `common/game/rdr/src`, the renderer | 12 | 143 | 65,304 |
| the other folders of `common/game` | 22 | 270 | 70,276 |

What is left out, and where the files' names come from, is the same as in the older build. There is no linker's map of this version.

## The compiler

**The same as the older build's: SN Systems' `ee-gcc 2.9-991111b` with Sony's assembler of 2.9-991111, `-O2 -g -G8 -ffast-math -fno-common`, one setting for all files.** It was tested again:

- **SN's compiler:** in the eight files with records the limits of `int` are written with 44 octal digits, and each unit names a temporary `.i` file.
- **Sony's assembler:** where an instruction reads a float register right behind the `mtc1` that sets it, there is a `nop` between the two, at all 1,055 of 1,055 places (older build: 1,005 of 1,005). SN's assembler doesn't put it there.
- **Options:** the older build's source, before anything was changed in it, was compiled for this game. Functions that match, of 2,017:

| options | functions |
|---|---|
| **-O2 -G8 -ffast-math -fno-common** | **1,804** |
| without -fno-common; without -g | 1,804 each, the same functions |
| without -ffast-math | 1,739 |
| -O3 | 1,533 |
| -G0 | 904 |
| -O1 | 351 |

`-g` stays in this project although the original was compiled without it, because the tools need the records.

## Types and variables

As in the older build: tables of more than 8 bytes are declared without their length, `ColliIndex` has a header of its own, and `struct _stringname` is another thing in menu.c and in goi_packs.c.

- **The names of picture numbers** (`NL_TEX_SPRITE_..._ENUM`) are made from this game's own tables NL_thd_spr_*, which have a picture's file name in each entry. In the older build all recorded names follow from its tables in the same way. The first number of each group comes from the functions that load it (gdc_SpriteSetMenu and others). The numbers of the empty groups BJAP and BENG are guesses; nothing uses them. TFRE, TGER and TSPA are our names, after the names of their files.
- The common pictures reach up to 140 (in the older build to 122), and the Japanese ones still begin at 125, so the two overlap.
- 26 tables with the lines of menus and with texts (menu.c: PauseRetry_strmTbl to CrazyBoxName_strTbl) lie in .data: they aren't `const` any more, as they are in the older build. LanguageMenu_strmTbl still is.
- gNewYPos1 and gNewYPos2 (menu.c) are unsigned: SaveBackupFunc turns them into floats as such.

## Functions without a prototype

The original calls some functions in files that hadn't seen their prototype. A float is then passed as a double, and the register behind the call is another one. `tools/extract.py` (UNDECLARED, NO_PROTOTYPE) lists them with the evidence, and `include/functions.h` says where they are called. Against the older build:

- **Rdr_AlphaAllItems** has one now in rdr.c: it has a parameter, and the register behind the call in Rdr_EndFrame is $v0. Without a prototype 2 of 118 instructions differ.
- **Res_PureUnloadAll** has none in ps2_gamemem.c: the register behind the call in Ps2_UnloadTitles is $v1 (17E21C). With a prototype 5 of 19 instructions differ. gd_pack.c has one: without it 2 of 71 differ in gdc_SpriteSetGame. For cgame.c and mloop.c nothing shows it.
- **Rdr_PrimAdd and Rdr_PrimLineThick** have none in naomi_stub.c, as Rdr_PrimLine: nlMultiLineTrnsl has $v1 behind both (199E94, 19A110). With the prototypes 4 of 177 instructions differ.
- LoadBigOne in CT_MainInit (with a prototype 55 of 253 instructions differ) and EndPsg_ClearIpBuff in replayChangeControl (2 of 986) are as in the older build. For Res_Load and Rdr_AANoClearEnable in main nothing shows it.
- In GameLoadAll Voice_Clear has none (with a prototype 2 of 176 instructions differ), and Res_PureLoad gets a parameter too many, as there.

Inp_FrameUpdate, Initialize_Replay, Initialize_Replay_Part and exec_loop_Replay are called without their argument, as there.

## Accepted forms

`config/accepted.csv` has them function by function, with this game's addresses. The number in front of the evidence is the one in [the older build's NOTES.md](https://github.com/lemiur/crazy-taxi-usa-decomp/blob/main/NOTES.md), which says why each form is needed; the numbers of instructions there hold here where the code is the same. Not needed any more: 3 in Err_AssertFail, which is empty, and 21 in pfPutc, which matches without the pointer that nothing reads.

- 13, the empty cases in nlsndIcsControl: without them 11 of 188 instructions differ, with one 12, with two or three 16. Four and five give the same.
- 35 in Put_Window_SpriteXandY: with the number itself 51 of 294 instructions differ.
- 34, the test in exec_loop that is certain: without it 13 of 156 instructions differ here.
- **40. Two equal arms** in GetLanguageNo (menu.c), `if (select) { ... } else { ... }` with the same statement in both. The original has `li v0,1; movn v1,v0,v1` (117574, 117578). The older build has these two in the arm of `if (select)`. When the statement stands alone the compiler makes a `sltu` of it, and all 5 instructions differ; the other forms that were tried gave no `movn` either. The test of select itself leaves no instruction, because the compiler puts equal arms together.
- **41. An empty loop** in Rdr_VUSkin (rdr_skin.c), `for (lp = 0; lp < pSkin->numTex; lp++) { }`. The original counts up to numTex and does nothing else (18DA88 to 18DAA0). Without it 305 of 385 instructions differ, because the loop also moves the addresses that are needed behind it to its front; at another place 292 and more. The older build doesn't have it. What stood in it can't be seen: a local that is set and not read, or something behind `if (0)`, gives the same instructions.
- **42. A local that nothing uses** in nlObjPutArrow (naomi_stub.c) and Ps2_ObjPutAlphaArrow (ps2_objalpha.c), `sVec3 v;`. The frame has 16 bytes at 0x40, behind m, that no instruction touches. Without the local it has 80 bytes instead of 96, and 4 of 325 instructions differ, only in the place on the stack. Its type and name are guesses, after nlObjPut, which has `sMat33 m; sVec3 v;`: a sVec4 or a small array would do as well, a float or a sMat33 wouldn't.

## Mistakes of the original

They are marked `// BUG:` in the source, and the older build's NOTES.md describes them. Those in functions whose code is the same are all still here. What is different:

- **Corrected:** Rdr_SetupCamera and Rdr_SetupCameraAngle (`=` for `==`). gdc_ExecStreamSongDisk (the time that is left of a song). Rdr_AlphaAddItem (no limit). AdvCamera3 (the camera gets the roll that is worked out for it). SelectMiniGameFunc (the drivers' values stand where it looks for them, and English has its own).
- **New: Mem_NewHeap** (mem.c) takes a block for the whole heap from malloc and then puts its two lists, 100,000 bytes, into the beginning of it, but doesn't make the heap smaller by that. So the heap ends 100,000 bytes behind its block.
- **New: SplitRender and Rdr_VUStripShapeRemoveScale** (rdr_shape.c) still write the distance where the fog begins to the first number at gRdr_Fog (187884, 1893A8), which the vector unit takes as the least value now, and nothing to the second, the greatest. That one is 0 at first, and later what another shape has left there.
- **In both versions, and only noticed here: Rdr_VUStripShapeClutSwap** (rdr_shape.c), for the cars, uses the program for fog and writes none of its four numbers.
- **Also in both, and only noticed here: SaveBackupFunc** (menu.c) passes `ret` to callWarnning when a card couldn't be formatted, but ret only has a value in the frame in which the window opens. The error stands in retBK.
- **New: the Japanese pictures** begin inside the common ones, see above.
- **Still here:** clutSwap isn't set in Rdr_VUSkin; refData1 is now.

## Not checked

- The game was never run for this project. What the comments say about it comes from reading the code.
- There is no link step: functions are compared one by one.
- 1,765 of the 1,862 matching functions that can be judged have the blocks and variables of the records. The 97 others differ in the same way in the older build: mostly a block without a variable (its NOTES.md, "Not checked"). For the 150 matching functions that have changed or are new there are no records to compare with.
- The six pictures of the loading screens in main.c aren't in the source: `config/game.json` names them.

## Tests of the tools

- `tools/selftest.sh` with Hard Hitter Tennis's folder: both comparison programs and the rule checker give what their examples ask for, among them 248 findings of the rule checker.
- `tools/tests/planted.sh`, a part of it: 61 cases in this project's own files, all as expected.
- `tools/tests/pairtest.py 100000` changed each of the 31,308 addresses in the matching functions once. 164 changes weren't noticed. All of them lead to the next one of two equal constants in the original, such as 0.4 beside another 0.4, so the function would do the same.
- **Planted mistakes:** `build/bin/mutate -s src -n 1 -r 20261227` tried 1,568 changes. 187 didn't compile, and 1,376 of the other 1,381 were noticed. `tools/compare.py`, on the changed sources, finds the same 1,376. Four of the rest give the same code: a number in the unreachable part of Strm_GetSize, a table of four instead of three numbers in spect_decomp, whose frame is rounded up, the last place of a factor in Timer_Init, whose quotient stays the same, and a number in a test of GetAverageAngle that always holds. The fifth, a letter in a text of PAL_SettingLoop's unreachable part, is found by `tools/compare.py` (CONSTANTS), not by `match`. Three rounds without `-r`, the default, tried 4,694: 499 didn't compile, 4,183 of the other 4,195 were noticed, and the 12 that weren't give the same code, too.
