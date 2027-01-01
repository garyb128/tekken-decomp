# Tekken (PS1, USA) matching decompilation

This project rebuilds the two executable programs on the USA Tekken disc and compares each rebuilt file byte for byte with the original.

| Program | Role | SHA-1 | Game functions in C |
|---|---|---|---:|
| `TEKKEN.EXE` | Tekken | `7821de6f4ca42d2bc383dea5710573f4e6f9b191` | 729 / 729 |
| `SLUS_000.06` | Galaga boot game, playable while Tekken loads | `0c3e1cdd7926877e3ba0da0ed3c719b1addf4bba` | 60 / 60 |

**What the byte match proves:** the complete rebuilt executable has the same bytes as the disc executable. It does not mean every routine is written in C. Sony library routines remain assembly, and a few short routines use inline assembly to match instructions GCC would not emit.

Readable alternatives for `DrawFighterPart` and `MakeJointMatrix` are inside `#ifdef NON_MATCHING`. The normal build excludes them and uses the byte-matching implementations. `tools/check_nonmatching.py` can compare their writes with the original code in an interpreter; that is a behavior check, not a byte-match check.

**AI attribution:** Claude, working in Claude Code under a person's direction, wrote the C, names, comments, tools, and this README. The build verifies machine code, not whether inferred names or comments are correct. Treat those as hypotheses and check them before relying on them.

The repository does not include disc data. Use your own copy of the game.

## Contents

- [Quick start](#quick-start)
- [Source map](#source-map)
- [Names and confidence](#names-and-confidence)
- [Matching a function](#matching-a-function)
- [Compiler-specific notes](#compiler-specific-notes)
- [What is known](#what-is-known)
- [Galaga boot program](#galaga-boot-program)
- [Credits](#credits)

## Quick start

Run these commands from the project root in Ubuntu or WSL. The toolchain installs under your home directory; no root access is needed.

```sh
bash tools/toolchain.sh
mkdir -p ~/tekken-disc
~/psx-decomp/bin/chdman extractcd -i "Tekken (USA).chd" -o ~/tekken-disc/tekken.cue -ob ~/tekken-disc/tekken.bin
python3 tools/disc.py ~/tekken-disc/tekken.bin disc TEKKEN.EXE SLUS_000.06
python3 build.py
python3 build.py galaga
```

The first build checks `TEKKEN.EXE`; the second checks the Galaga boot program `SLUS_000.06`. Both should print `OK`.

## Source map

The descriptive filenames group code by what its functions do. They are not recovered Namco filenames. Exact segment start addresses live in `tekken.yaml`; some groups may span more than one original source file.

| File | Main contents |
|---|---|
| [startup_math.c](src/startup_math.c) | Entry point, startup checks, and math helpers |
| [round_flow.c](src/round_flow.c) | Match and round state, fight HUD, winner and round-end flow |
| [fighter_input_motion.c](src/fighter_input_motion.c) | Input history, command matching, motions, throws, and hit reactions |
| [combat_render.c](src/combat_render.c) | Combat checks and rendering helpers |
| [camera_image_queue.c](src/camera_image_queue.c) | Demo and fight cameras, image queue |
| [join_menu.c](src/join_menu.c) | Free-play, start prompts, and join prompts |
| [title_screen.c](src/title_screen.c) | Title flow, texture loading, title graphics |
| [character_select.c](src/character_select.c) | Character list, continue, versus screen |
| [credits_rankings.c](src/credits_rankings.c) | Ending, name entry, rankings, credits |
| [menus_options.c](src/menus_options.c) | Versus select, options, records, memory card, key setup |
| [cpu_ai.c](src/cpu_ai.c) | CPU decisions and move selection |
| [disc_movie_audio.c](src/disc_movie_audio.c) | CD reads, movies, background music |

## Names and confidence

698 of 729 functions and about 845 globals have names. The remaining 31 functions and 44 globals use `func_XXXXXXXX` or `D_XXXXXXXX`. Thirty unnamed functions are empty. Of the unnamed globals, 20 are tables unused by C and 13 are written but never read.

- Functions use `PascalCase`; globals use `gCamelCase`.
- Names from the game's own debug messages are retained, including `start_cd_read_complex`, `ActInit`, `LoadTiz`, `reqLoadTiz`, `jprint`, and `himoInit`.
- Sony library routines use their PsyQ names. Some are located inside the game-code range, including libgpu and C versions of libgs matrix functions.
- Other names describe observed behavior; they are not verified Namco names. Keep the address when a purpose is uncertain.
- The entry function is named `main`; GCC emits the original `__main` call for that name.
- `include/fighter.h` defines shared structs and offsets for `Fighter`, `Motion`, `Cancel`, `HitReaction`, and `Cpu`. Some files use smaller local structs because those are needed to match the original.
- Struct members use `camelCase`. About 15 remain `fXX` because their purpose is unknown; `pXX` marks padding.
- Fight flags in `include/fighter.h` include `GUARD_*`, `STANCE_*`, `STATE_*`, and `ATTACK_*`. `STATE_GO`, `STATE_BACK`, `STATE_LOW`, `STATE_SPECIAL`, and attack ranges come from debug text. State bits `0x1000` and `0x2000` remain unknown.
- Nine accesses still use raw offsets such as `M2C_FIELD(p, s16 *, 0x10)`; other code indexes objects as arrays, for example `p[10]`.
- `gCommandN` stores the button sequence for command `-N` in a move's cancel list.
- `gBootDoubleShip` through `gBootCheat` at `0x80140000` hold results left by Galaga. `CheckDevilUnlock` opens Devil when the last stage was perfect, with at most one continue and without the double-ship cheat.
- Least certain members are `headX/Y/Z`, `throwEscapeChance`, `mashLeft`, `idleMoveChance`, `spacingTime`, and `hasFallen`.

To add function or global names, put `ADDRESS Name` lines in a file, run `python3 tools/rename.py FILE`, then run `python3 build.py --split`. The build must print `OK`; this proves the binary still matches, not that the new name is right. If splitting leaves a table for a function already in C, add `// force_not_migration:True` to that function's line in `symbol_addrs.txt` and add an `INCLUDE_RODATA`.

To rename struct members, put `FILE STRUCT OLD NEW` lines in a list and run `python3 tools/fields.py FILE` (requires clang), then run `python3 build.py`. Shared structs can affect many files; edit `include/fighter.h` by hand.

## Matching a function

1. Find `INCLUDE_ASM(..., func_XXXXXXXX)` in `src/`. Its assembly is under `asm/nonmatchings/`.
2. Draft C in `scratch/draft/func_XXXXXXXX.c`.
3. Compare it with `python3 tools/compare.py scratch/draft/func_XXXXXXXX.c func_XXXXXXXX`.
4. When it prints `MATCH`, run `python3 tools/land.py func_XXXXXXXX`, then `python3 build.py`. The build must print `OK`.

After editing `tekken.yaml` or `symbol_addrs.txt`, run `python3 build.py --split`.

| Tool | Purpose |
|---|---|
| `draft.py [MIN-MAX]` | Draft remaining assembly functions with m2c and known rewrites; keep the best in `scratch/draft/` |
| `sweep.py SECONDS FUNC...` | Try local types, statement order, and loop headers; save a match or the best attempt |
| `vary.py FILE.c [SECONDS]` | Try combinations of alternatives marked in a C file |
| `permute.py [SECONDS] [MIN_SCORE] [MAX_SIZE] [JOBS]` | Run decomp-permuter on near matches |
| `check_nonmatching.py [CASES]` | Compare readable `NON_MATCHING` C with original code's writes in an interpreter |
| `land.py [FUNC...]` | Move matching drafts into `src/` and retest the containing file |
| `rename.py NAMES.txt [--dry]` | Rename functions and globals from address/name pairs |
| `fields.py LIST.txt [--dry]` | Rename struct members with clang-assisted type checking |
| `tidy.py [FILE...]` | Keep C simplifications only when compiled instructions remain identical; run in WSL |

The compiler-specific notes below explain why some exact-match C looks unusual. `permute.py` finds code that compiles to the right bytes, not necessarily code someone would write. Run `tidy.py` on its output, then rewrite carefully. No `new_var` copies remain. Three `do { } while (0)` blocks and 18 functions with `goto` remain because cleaner forms did not match; the GTE loops, `TestHits`, `ReadCdFile`, and `LoadStage` use deliberate jumps. No m2c names such as `temp_v0`, `arg0`, or `sp10` remain.

## Compiler-specific notes

### Shapes that matter with this compiler

- `if (a) { r = x; } else { r = y; } return r;` and early `return`s compile differently. Try both.
- `x & 0x8000` and `(s16) x < 0` differ. So do `*p++` and `p[0]`, `p[1]`.
- m2c drops arguments that a function only passes on. Compare with the registers set before each `jal`.
- Two identical `case` bodies get merged. The order of the strings shows where the first one was.
- Fixing up `(*p & 0xFF000000) | (q & 0xFFFFFF)` is a `P_TAG` bitfield assignment.
- `(*(T *) &symbol)` compiles worse than declaring the symbol as `T`.
- The scheduler moves a load past a store when one is a struct member behind a pointer and the other is a plain
  global. If the original kept the order, both were struct members, or both plain. `volatile` also keeps it.
- In a loop that walks a struct pointer, offsets are relative to the member the source touches last.
- A constant kept in a register over a branch was a variable, often `s16`: `s16 y = 14;`.
- A stack frame 8 bytes too big had an unused local: `s32 unused[2];`.
- `abs(n)` is built in and leaves `nop`s that `if (n < 0) n = -n;` does not.
- The random number step is `(seed = (seed + 1) * 69069) >> 16`.
- When a draft is above 0.9, rewrite it as the C a person would have typed (`switch`, structs, `for`, `x++`)
  before running `permute.py`. That solves more, and leaves readable code.
- `li v0,0x80` before `sb` is a store to `u8`; `li v0,-128` is a store to `s8`.
- Two calls to `GetGraphType` before `SetDrawMode` are the PsyQ `getTPage` macro. `include/common.h` has that
  one, the PsyQ primitive types and `RND()`.
- The increments at the bottom of a loop come out in the order of the `for` header: `for (...; i++, p++, q++)`.
- `extern S32 D[];` with `typedef struct { s32 v; } S32;` indexes from the absolute address (`lui at`). Plain
  `extern s32 D[];` keeps the address in a register.
- `s32 unused[2];` adds its 8 bytes below the spill slots. An extra `s16` copy of a variable adds them above.
- `if`/`else` that store to the same global put the constants in delay slots. `?:` does not.
- `s16` parameters and `s32` parameters cast to `(s16)` at each use compile differently. Try both.
- `p->x = a + 15; p->x -= n;` stops the compiler folding the two constants together.
- Tables in `8001xxxx` are `const`: `extern const T D_8001ABCD[];`. Loads from them move above stores. Tables in
  `8009xxxx`/`800Axxxx` are not.
- `move a3,a0` at the top of a function when `a0` stays free is a local copy of the parameter: `Dst *p = dst;`.
  When the parameter's register is reused for something else, the source assigned to the parameter itself.
- Pointers in `{ s32 *p = &a; ... }` blocks of their own let the scheduler see that two stores do not overlap. One
  `p` assigned several times does not.
- `x << 1` stops the compiler turning `(x * 2) * n` into `x * (2 * n)`.
- `if ((v = p->x) != 0)` saves the extra move that `v = p->x; if (v != 0)` leaves.
- Two globals that sit inside one struct (`800DE050` and `800DE064`) share a base register only when both are
  written as members of it.
- `li a0,-32768` instead of `0x8000` in a 16-bit sum: the operands were `s16`, not `u16`.
- `r[n + i]` in a loop keeps `n + i` in a register. `r[n]` with `n++` turns into a moving pointer.
- `++x` on a `volatile` reads it again afterwards.
- A constant stays inside a loop when the loop is long enough. If the original hoists it and yours does not, your
  loop has too many instructions before optimization, and the other way round.
- Large state machines are easier than they look: write clean C straight from the assembly (`switch`, structs, `for`)
  and skip the m2c draft. Most of the 300-900 instruction ones came out nearly right on the first compile.
- The same value loaded from memory several times with no store in between: the source stores between the loads, and
  the scheduler moved the stores down. `a.x = b.x + d * n / m;` three times, not three temporaries and three stores.
- A constant kept in a register for a loop store, next to other moving pointers: the store is duplicated in both arms
  of an `if`/`else`. An assignment right after an inner `if`/`else` can also turn up in both arms.
- `case 0: break;` changes the order of the comparisons in a `switch`. `return (u8) 0;` keeps equal cases apart.
- `h->f = s->f; if (h->f != 0)` reads the value back. `if ((h->f = s->f) != 0)` does not.
- `p = base + i;` before `q = base;` in each arm of an `if` shares the address load. The other order does not.
- `x = c ? 5 : 1;` and `x = 5; if (!c) x = 1;` give different register priorities. So does one loop counter used for
  two loops against two counters.
- `u32` in `>>` gives `srl`, `s32` gives `sra`. `(s32) u16_value % 8` keeps the signed rounding code.
- `r = c ? x + K : r;` after `r = x;` keeps the extra copy that a plain `if` merges away.
- `k = 0x40; if (1) { k = 0x42; } p->code = k;` keeps a constant inside an inner loop.
- `s16 D[]` indexed `D[c * 3 + n]` keeps the table address in a register. An array of structs uses `lui at`.
- Several exits: one `return r;` at the end and `goto out;` elsewhere, or `break` out of a `switch` to one shared
  `return 0;`. The second form also frees the delay slot in the `switch` dispatch.
- A repeated declaration problem in one file usually means a symbol is an array there: `extern u16 D[]` plus `D[0]`,
  not two scalars with casts.
- `D[c < 100 ? 0 : 1]` gives `move a0,base; addiu a0,base,4`. `p = D; if (...) p++;` gives `addiu a0,a0,4`.
- `y = 2; f(a, y);` reuses a variable from elsewhere in the function and moves it to another register.
- A local that must sit one stack slot higher is declared inside the loop body, not at the top of the function.
- A frame larger than needed means an unused local array.
- Constants are hoisted out of a loop until a budget runs out. The budget depends on the instruction count before
  optimization, so `code = 0x64; code |= 1;` or `s++; p = s;` can change which constants stay inside. The `.loop`
  dump of `cc1 -da` lists each decision.
- The `.greg` dump of `cc1 -da` shows allocation order and conflicts. Read it before trying variants at random.
- A sign-extension kept on a value that fits in a byte means the variable is assigned more than once.
- When only the registers differ, try the order of the statements first. Shuffling declarations rarely helps.
- If a match in `scratch/draft/` "differs in context", another declaration in the file is at fault. Give the shared
  symbol its real type once, at the top of the file. A `#define` in the draft is not carried over: expand it.
- PsyQ primitive macros set the code twice: `p->code = 0x64; p->code |= 1;` (`setSprt` then `setShadeTex`). The output
  is the same `0x65`, but the extra instruction changes what gets hoisted out of the loop.
- When both arms of an `if` end in the same statement, the compiler merges them. A stray `nop; move` before the join
  is the sign: write the statement in both arms.
- `for (i = 0, full = 200; ...)` and `full = 200; for (i = 0; ...)` load the constants in a different order.
- Register copies before a run of stores mean variables were rotated (`t = a; a = b; b = c; c = t;`), not that a table
  was typed out by hand.
- Parameters copied into locals get later stack slots than the parameters. Slot order shows declaration order.
- Read all the struct fields first, then write: `s32 w = t->w; u8 a = t->a;`.
- Temporaries shared between two blocks are allocated differently from one set per block. Try both.
- Allocation priority is `floor(log2(refs)) * refs / live length`, with refs weighted by loop depth. Ties go to the
  variable declared first.
- Repeating a constant assignment in a branch (`g = 6;` again) stops the compiler using the known value.
- After many failed tweaks, rewrite the function from scratch in plain code. `MatchCommandStep` resisted about 970 variants of
  an old draft and matched on a natural rewrite.
- Check every callee's return type against its definition. An `int` result copied to a second register, where the target
  has one, means the function returns `s16` (`Atan2`).
- Temporaries used in one block are allocated before variables that span blocks. A scratch variable reused in several
  arms spans blocks and moves to another register.
- Several `return n;` count as several uses of `n`. `goto end;` with one `return n;` lowers its priority.
- A dead assignment at the end of a block (`w = 0;`) lengthens a variable's life. It can decide which of two copies is
  kept, or stop a hoist.
- `for (i = 0, o = p; i < 2; i++, o = q)` and `p = q;` at the end of the body fill delay slots differently.
- Use the field type to read `x - 1024`: `s16` gives `addiu -1024`, `u16` gives `li 0xfc00`.
- Count the `%d`s in a format string. A missing `printf` argument shows up as a variable in the wrong register.
- `land.py` compares jump tables by offset, so it rejects a draft that holds other functions first ("strings or tables
  differ"). Insert the function by hand and let `build.py` decide.
- Before drafting a large function, look for a matched sibling to copy from. `jprint` came from
  `jprint2` and was 91 of 1379 instructions off on the first try.
- In a large function, give every section its own block-local variables. In `UpdateHimo` this alone went
  from about 300 differences to 61. Sharing one variable between `switch` cases does the opposite: it raises
  its priority.
- Stack order of arrays and matrices shows which scope they were declared in. Order of spilled variables shows
  the order in which they were declared or created.
- Storing through `*(s32 *) &p->x0` blocks hoisting of globals out of the loop. A struct with `s32` fields
  does not.
- `switch ((s32) c)` on a `u8` avoids a late `andi`.
- `p->x = r = 0x8000;` and `r = 0x8000; p->x = r;` allocate differently.
- `land.py` also reports "strings or tables differ" when only the padding before a table differs. Insert the
  function by hand and let `build.py` decide.
- `do { ... } while (0)` macros raise the register priority of everything used inside, with no other code
  change. Try them when only registers differ (`PUT` in `UpdateOptionMenu`, `SETUV` in `DrawRoundTimer`).
- The return type of a callee matters even when its result is unused. `void` against implicit `int` moves
  instructions around the call (`UpdateWinCameraA`).
- A copy `r = w` stays a separate register only when `w` is assigned again later in the function.
- A missing `move` usually means the variable is `s16` and the compiler can prove the value fits.
- `abs()` gives `bgez; move; negu`. A `?:` macro gives a different branch order.
- Sine and cosine: read `gSinTable[a]` first, then `gSinTable[a + 0x400]`. When all products come before
  any division, name the products and negate the sine in place.
- `z = back + z` swaps the `addu` operands of `z += back`.
- Globals that belong to one struct (camera angles in `DrawBackgroundLayers`) are not reordered past table loads.
  Separate scalars are.
- GCC pushes arithmetic into both arms of `?:`, so write a `WRAP()` sum as one expression.
- `cond ? expr : 0` puts the zero in the branch delay slot after a call.
- `if (y > 0) { s32 h = y; ... }` with an `s16 y` gives a `move` in the delay slot.
- Small search loops and "previous ring entry" helpers were static inline functions (`UpdateFighterMovement`).
- Dead code changes the result even though it leaves no instructions. Try it when everything else is right:
  - `if (x) { v = 0; break; }` with `v` never read leaves a hidden label, which stops GCC merging the tests on
    either side (`DrawCreditLine` kept an `andi` this way).
  - A dead expression with the same literal in two places counts as one more item hoisted out of the loop, so
    something else stays inside (`DrawField`). The variable must be read somewhere, or the write is dropped
    too early.
  - A use that cancels out after register lifetimes are computed, `+ ((v << 8) & 0xFF)`, keeps `v` alive longer.
    It fixed one register in `CpuWantsAttack` and an unused stack slot in `UpdateHimo`. These are marked `FAKE`:
    they match, but the original source was surely something else.
- Search for a feature (a regex on the assembly), not for the lowest score, when one instruction is missing.
- `include/gte.h` has the coprocessor macros. A `goto` loop skips the loop optimiser, `register ... __asm__("$8")`
  pins a register, and an empty `__asm__("")` before a branch keeps its delay slot empty.

## What is known

| | |
|---|---|
| Compiler | GCC 2.5.7 `-O2 -G0`. Of 267 auto-drafted functions, 136 match on 2.5.7; the next best version matches 65 |
| Read-only data | `80010000`-`8004488C` |
| Game code | `8004488C`-`8007C2C8`, 729 functions |
| Sony libraries | `8007C2C8`-`80097F38`, May 1995 era. Kept as assembly; 194 functions named by signature |
| Data | `80097F38`-`800B8000` |

- Source file names (`battle.c`, `hrbg.c`, ...) come from error strings in the game. The descriptive names in `src/` label unnamed code groups by what their functions do; they are not recovered original filenames. Their start addresses are recorded in `tekken.yaml`. A group may combine more than one original file.
- GCC writes each file's strings and jump tables in function order, and aligns tables to 8 bytes from the start
  of the file's data. File boundaries here follow from that. They are consistent with the data, but one can still
  be a few functions off, and a descriptive source group may combine more than one original file.
- A string shared by several functions lives in the first one. Until that one is in C, the others declare it `extern`.
- 4 functions were almost certainly hand-written assembly (`addi`, empty delay slots GCC would fill). They are in C and match, but only
  because that C names the registers and uses inline assembly for single instructions, so it is not what Namco wrote:
  - `DrawFighterPart` and `MakeJointMatrix`: the logic is C, with inline GTE, `addi` and `mult`/`mflo` instructions. Read the versions
    under `#ifdef NON_MATCHING` just above them instead. Those are plain C that does the same but compiles to other bytes, so the build
    leaves them out. `tools/check_nonmatching.py` runs them and the original on random input and compares every byte they write.
  - `WarmBoot` (`warmboot.c`) and `GetReturnAddress` (`stubs.c`): three and two instructions, C with global register variables.
- `src/boot.c` is not GCC output. It matches Sony's MIPS C 2.11 at `-O2`, the compiler the PS1 BIOS was built with.
  `build.py` compiles the files in `MIPS_CC` with it and checks their strings against the original.

## Galaga boot program

`galaga/` has its own `galaga.yaml`, `symbol_addrs.txt` and `src/`. `python3 build.py galaga --split` after editing the first two.
`src/boot.c` and `src/libgpu.c` are the same source in both programs: `galaga/src/` only includes them.

| Address | What |
|---|---|
| `80150000`-`8015126C` | Read-only data |
| `8015126C`-`80158180` | Game code: `main.c`, `movie.c`, `load.c`, `galaga.c` |
| `80158180`-`8015AA74` | The stub that starts `TEKKEN.EXE`, `libgpu.c`, start-up code, `boot.c` |
| `8015AA74`-`8016F2F8` | Sony libraries, kept as assembly |
| `8016F2F8`-`801C0800` | Pictures, sounds, stage data |

- Every function and global in its C code has a name, again worked out from what the code does. The library functions from
  `SsInit` to `SsSeqCalledTbyT` were named by how they are called, not by signature.
- Only the start of `load.c` (`80153550`) follows from the data. Where `movie.c` and `galaga.c` start is a guess.
- `UpdateGalaga` is the whole game in one function of 2,785 instructions. Some of its odd C is there only to get the original's
  registers: `w = b`, `z` used for two things, the same three lines in both halves of an `if`.
- Up, L1, triangle and cross held on the second pad at the start gives the double ship.
- The company logo movie player (`RunIntroMovie`) is complete, but `main` starts past it.

## Credits

Decompiled by Claude, an AI by Anthropic, with a person directing the work.

Compiler flags and build approach from [rr-decomp](https://github.com/kazuyette/rr-decomp) (MIT). Tools:
[splat](https://github.com/ethteck/splat), [maspsx](https://github.com/mkst/maspsx),
[m2c](https://github.com/matt-kempster/m2c),
[decomp-permuter](https://github.com/simonlindholm/decomp-permuter), [old-gcc](https://github.com/decompals/old-gcc),
[psx_psyq_signatures](https://github.com/lab313ru/psx_psyq_signatures),
[newscc](https://github.com/gage-marshall/newscc). `src/boot.c` follows the C in
[aloha](https://github.com/NotExactlySiev/aloha).
