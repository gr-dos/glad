# Porting Gladiator to GR-DOS: investigation

For [issue #1](https://github.com/gr-dos/glad/issues/1). January 2027.

## Recommendation

**Go for a prototype. No public release until the licensing gate is
passed.** Port the original DOS source of Gladiator 3.8K (not OpenGlad) as
a **16-bit, large-model, real-mode program** built with Open Watcom C++,
libc16 and libkitchen16, for a **286 or better with VGA**. Sound is left
out of the first release.

Three things could still stop it:

1. **Licensing.** The evidence found so far is not enough to release on.
   The [gate](#the-release-gate) says what would be.
2. **Memory.** The largest levels do not fit in 640 KB as the game is
   written. Sprites must be cached, and some structures made smaller.
3. **Speed on a 286** has been calculated, not measured.

The prototype (milestone 1) answers the last two, against
[criteria](#success-criteria-for-milestone-1) set now. If it fails them,
stop and decide again. A 32-bit version is
[another possible project](#the-alternatives), not an automatic fallback.

The experiments can be repeated: see [experiments](../experiments/README.md).

## What was established

| Question | Answer | How |
|---|---|---|
| Is the original DOS source available? | Yes, all but the sound mixer | OpenGlad 0.1 archive |
| Does it still build? | Yes, as a 32-bit program, after about six one-line fixes, with sound stubbed out | [`build32`](../experiments/build32) |
| Does the rebuilt game work? | Menus, level loading and the start of one level look the same as the 1998 `glad.exe` | [`run32`](../experiments/run32), in DOSBox-X |
| Does it run on GR-DOS? | Yes, both the 1998 program and the rebuild, into a level | GR-DOS 1.44 MB floppy in DOSBox-X and QEMU |
| Can it be 16-bit? | All 29 files compile for the 8086 and link with libc16, but for the assembly and a small C++ runtime. It has not run | [`trial16`](../experiments/trial16/build) |

Only a few seconds of one level were played. Sound, saving, joystick,
multiplayer and real hardware were not tested.

## Upstream

Use **`openglad-0.1.zip`** (2 July 2002) from
[SourceForge](https://sourceforge.net/projects/snowstorm/files/OpenGlad/OpenGlad-0.1/):

| File | SHA-256 |
|---|---|
| `openglad-0.1.zip` | `6d1dcf1239ff018f9bc0840886db6af9edbebf5de563adf0d4b02167dfc413ce` |
| `graphics.001` | `405641774b9fce8b47ff2e0c2578f0f99466bc5641e0f4733369494eb5815706` |
| `levels.001` | `0b18c5c898d7a7ca20596776f4dc53cb02fd2aef184dae61384a445f601a2584` |
| `glad.exe` (1998, for comparison only) | `1358d741d9459fe092f32970b976ea19d44c0062441004804eaba47d83086016` |

Its release notes call it "a completely unaltered version of the Gladiator
3.8 source that was given to Snowstorm by FSGames". The readme's last
revision is 3.8K, 4 September 1998.

- **Not OpenGlad's git history.** Its first 12 commits (to `6a44a2a9d`)
  import the same tree, but about 300 binary files in it, including
  `graphics.001` and `our.pal`, were damaged by line-end conversion.
- **Not current OpenGlad.** It is an SDL program with years of changes to
  the game. It is useful for finding known bugs; its fixes are GPL too.
- **Not `glad38.zip`**, the shareware release: it is a program without
  source, under shareware terms.

## Licensing

| Material | Status | Action |
|---|---|---|
| Game source | GPL. `license.txt` is version 2; the readme says "open sourced under the GPL" and names no version | `GPL-2.0-or-later`, once the gate is passed |
| Graphics, palette, levels | In the same release, with no separate terms, and no statement that covers them by name | Blocked by the gate |
| Sound effects (`*.SOU`) | In the same release. Who recorded them is not documented | Leave out; blocked by the gate |
| Sound mixer (`smix.c`, `detect.c`) | "Copyright 1995 by Ethan Brodsky. All rights reserved". **Not GPL** | Do not use; write a new one |
| `dos4gw.exe` | Rational Systems, proprietary | Do not ship |
| `scen/denu`, `scen/david`, `scen/derek`, and `SCEN244` to `SCEN249` loose in `scen/` | Levels sent in by players; no permission found | Do not ship |
| `boost.exe` | Its text says public domain; no source | Not needed |

**GPL version.** FSGames' release has the text of version 2 and names no
version. Section 9 of that text then lets a recipient choose any version,
which allows `GPL-2.0-or-later`, as dist16 needs. The porters' notices of
August 2002 (`85c712935`) say "version 2 ... or (at your option) any later
version", but those are the porters' words, not FSGames'.

**The mixer.** The 0.1 archive already omits it. Snowstorm's readme of
3 July 2002 says it was "freeware but not GPLed" and had been removed. It
is still in the first git import, another reason not to use that.

**What is weakest.** The GPL grant is known only through Snowstorm: the
release, its readme and its
[news item](https://sourceforge.net/p/snowstorm/news/2002/07/big-steps/).
FSGames' own page is gone, and the Wayback Machine refused requests during
this work. It has a
[copy from December 2002](http://web.archive.org/web/20021204192432/http://www.fsgames.com:80/glad/)
that someone should read and record.

### The release gate

Asking FSGames is a way to get evidence; it is not evidence. **Nothing is
released until each row below has its evidence recorded in
`docs/PROVENANCE.md` and reviewed.** If a row cannot be met, what it covers
is left out, and if the game cannot do without it, there is no release.

| Covers | Enough | Not enough |
|---|---|---|
| Code | FSGames' own words, in a message from one of the authors that may be published, or on an archived page of theirs, that Gladiator's source is under the GPL | Snowstorm's statements alone; no answer |
| GPL version | The same words saying "version 2 or later"; or naming no version, with the version 2 text, relying on section 9 | "Version 2 only", which dist16 refuses |
| Graphics, palette, levels, texts | FSGames' own words that the release covers the game's data too, and that they made it or may license it | The files being in the archive |
| Sounds | The same, and where each was recorded or came from | As above |
| Anything by someone else | That person's permission, under a license dist16 accepts | FSGames' permission alone |

**Status: no row is met.** If the authors cannot be reached and no page of
theirs says it, the project stays unreleased. Replacing the data with new
work would clear the data rows, but not the code's.

A public repository distributes what is in it, so the same gate applies to
committing the original source or data here. Until then, scripts download
them from SourceForge, and only patches are committed.

### What is in the data files

[`inventory.txt`](../experiments/results/inventory.txt) lists each file of
`LEVELS.001` (54 levels) and `GRAPHICS.001` (280 pictures), with its
SHA-256, and each level's title. Each was compared with every level and map
in the three players' directories, also ignoring the header that
renumbering a level changes:

- **None of the players' numbered levels is in `LEVELS.001`,** nor are
  their maps in `GRAPHICS.001`.
- **Three files match ones in `denu`:** `TEST.FSS`, `TEST.PIX` and
  `SCEN0001.PIX`, the last two being the same picture, the map of the first
  level. That directory also has a copy of the game's own data, so they
  probably came from the game, but this is not proven. Leave `TEST.*` out.
  Ask about `SCEN0001.PIX`, which the game needs.
- **`SCEN61` is titled `DAYOFDRA.MOD`,** unlike any other. Ask who made it.
- **No author is named** in any level. An altered copy of a player's level
  would not have been found, so FSGames must confirm the whole list.

The package is built from a list of approved files, each with its SHA-256
and its row of the gate, and the build fails on any other file.

Credit in `COPYING.TXT`: Chad Lawrence, Doug McCreary, Tom Ricket, Mike
Scandizzo and Doug Ricket.

## The program

29 C++ files for the game, about 200 KB of 8086 code. It was built with
Watcom C++ 10.0 for the DOS/4G extender. It uses VGA mode 13h, its own
keyboard and timer interrupt handlers, the mouse, and a joystick. Up to
four players share the keyboard. There is no music.

### Memory in a 16-bit build

| | KB (1,000 bytes) | |
|---|---:|---|
| Code, data, libraries and a 16 KB stack | 310 | measured, without the assembly and C++ runtime |
| Off-screen buffer | 64 | 320 x 200 |
| Map tiles | 34 | measured |
| **Always needed** | **408** | |
| Sprites | 100-176 | by level, of 274 in all |
| Characters, items | 20-227 | 66 to 756 a level, at about 300 bytes (an estimate) |
| Collision map | 160 | as written; about 11 if sized to the level |

The sprite figures count what each level file places or generates
([`levels.txt`](../experiments/results/levels.txt)). The player's own team
can add more.

With roughly 560-590 KB free, about 165 KB is left for the last three
rows. Small levels fit. `SCEN30` needs about 325 KB and `SCEN88` more. To
close the gap:

- size the collision map to the level;
- load sprites when first used, and drop the least used. The ones for
  weapons and effects are 89 KB and always loaded today;
- keep evicted sprites in XMS if there is any, otherwise reread the disk;
- overlay or split off the menus (`picker.cpp`, 44 KB of code and 14 KB of
  text), which are not needed during a level;
- use smaller types in `walker` and `statistics`, now 258 bytes together.

### Limits within the total

Enough memory in all is not enough. libc16's large model also limits:

| Limit | Now | To measure in the prototype |
|---|---|---|
| `DGROUP`, 64 KB with the stack | 34.7 KB, 16 KB of it stack | Again when it runs, and how deep the stack gets, interrupts included |
| One allocation, 65,530 bytes | Screen buffer 64,000; largest sprite, `GOLEM1.PIX`, 41,475; `screen` 17,068 without its buffer | The largest request, and any that fails |
| One code segment, 64 KB | `picker`, 44 KB | The link map |
| Heap blocks: 2 bytes and rounding, at least 12; arenas of 64 KB at most | Thousands of 8-byte `oblink`s take 12 each, and large sprites leave gaps at the ends of arenas | Bytes asked for against bytes taken; the largest free block after ten levels |
| Peak use | Not known | At each change: start, menu, loading a level, playing, back to the menu. Loading may hold old and new data at once |

**16-bit mistakes to look for.** The compiler does not report these:

- Far pointers wrap within their segment. libc16 promises that an
  allocation does not cross one, but code that steps before a buffer or
  past its end, as clipping code can, will wrap instead.
- `int` arithmetic overflows at 32,767. `read_pixie_file` multiplies a
  sprite's size as `int`, and `GOLEM1.PIX` is above that.
- Sizes written for 32 bits. `intro.cpp` allocates `new int` to hold a
  pointer: 2 bytes for 4.
- `printf` formats: `%d` given a `long` misreads everything after it.

### Other 16-bit work

- **`screen` is over 64 KB**, as it holds the off-screen buffer, which has
  to be allocated separately. The collision map has the same problem.
- **Assembly:** four copy loops, and the keyboard and joystick code. All
  short, all to be rewritten.
- **C++ support:** small, and no change to libc16. See [C++](#c).
- **Functions** libc16 lacks: `inp`, `outp`, `itoa`, `_enable` and
  `_disable`. They can go in this repository's own module, as in Sopwith's
  `src/port16.asm`; the trial defines them in its header. libkitchen16 has
  `pow`, used for costs and keys, but not single-precision `float`
  (`__FSD`, `__I4FS`), which a few sums in `picker.cpp` use: make them
  `double`.
- **`int` is 16 bits.** The source mostly says `short` and `long`, which
  helps; the file formats already use fixed sizes.
- **Setting the clock.** On exit the game sets the DOS date and time, to
  make up for stopping the clock. Chaining the timer interrupt is better.
- **Timer mode.** It programs the timer with `0x3C` (mode 6, an alias of
  2). QEMU treats that as one-shot, so **the original freezes at the first
  logo in QEMU**, on any DOS. `0x34` fixes it, which GR-DOS's QEMU tests
  will need.

### C++

The game is mostly C with classes: about 25 classes and 290 methods in
25,000 lines. It uses single inheritance, 16 virtual functions (nearly all
in `walker`) and 32 overloaded method names. It has no templates,
exceptions, RTTI or operator overloading. `fstream.h` is included but not
used.

**Keep it in C++.** Converting to C is possible, but would touch nearly
every file and some 1,500 method calls, would make comparing with the
original harder, and would save little memory or time. It is the fallback
if the C++ support goes badly.

**The support does not belong in libc16**, which stays a C library. It is:

| Part | What |
|---|---|
| A header wrapper | Includes libc16's headers inside `extern "C"`, and makes `NULL` plain `0` and hides their `wchar_t` typedef |
| Four operators | `new`, `delete`, `new[]`, `delete[]`, on `malloc` and `free` |
| Four compiler helpers | `__wcpp_4_undefed_cdtor__`, `__wcpp_4_lcl_register__`, `__wcpp_4_data_init_fs_root_`, `__wcpp_4_data_module_dtor_ref_`: constructors and static objects |

With a [trial wrapper](../experiments/trial16/include/cxx16.h), all 29
files compile against the unmodified headers of libc16 1.00 and
libkitchen16 0.04, and link with their libraries. What is left undefined
([`trial16.txt`](../experiments/results/trial16.txt)) is the eight symbols
above, the two `float` helpers, the removed assembly, and one constructor
wrongly marked `inline`. The helpers must be written from their documented
behavior, not copied from Open Watcom's runtime.

**A list of missing symbols is not a contract.** It says what the linker
wants, not what each helper must do. So before the game relies on it, the
support gets its own tests, run under DOSBox-X in the large model:

- constructors and destructors: order, members, base classes, arrays, and
  objects local to a block;
- virtual calls through a base pointer, at each level of a class tree as
  deep as the game's, and from a constructor;
- `new`, `delete` and their array forms, for classes with and without
  destructors, and deleting a null pointer;
- running out of memory: what `new` returns, and that no constructor then
  runs. The game rarely checks, so the port has to add checks;
- static objects, global and local to a function: built once, before
  `main` or at first use, and destroyed at exit;
- calls between C++ and libc16 in both directions, with far pointers,
  `long`s and callbacks, checking that `DS`, `SI`, `DI` and `BP` survive.

**The link map is checked too.** CI fails if any module comes from a
library other than libc16 and libkitchen16, if anything is undefined, or if
the program has Open Watcom's runtime banner. The banner alone, which is
what dist16 looks for, would miss a stray C++ helper. In the trial, every
module comes from the game or those two libraries, and there is no banner.

**Where it goes: this repository first**, in a directory of its own
(`src/cxx16/`), with nothing of the game in it and under the MIT license,
so that it can be moved out unchanged. Make it a separate repository, a
partial `libc++` for GR-DOS, when a second program needs it. Doing so now
would mean releasing, versioning and pinning a library with one user,
before its interface has been tried.

## Sound

The first release has no sound. This is what the original does, and what a
replacement needs.

### The original

`smix.c` is a software mixer for digitized effects. There is no music and
no FM synthesis. This is from reading the code; it has not been run.

1. All 16 effects, raw signed 8-bit samples of about 208 KB in all, are
   loaded at startup.
2. Starting a sound takes one of 8 voices. If all are busy, the new sound
   is dropped.
3. DMA plays a buffer of two 512-sample blocks at about 22 kHz, mono.
4. After each block, about 43 times a second, the card interrupts. The
   handler mixes the next block: each voice goes through a volume table and
   is added to a 16-bit buffer, clipped to 8 bits for 8-bit cards.

It supports only the Sound Blaster family and compatibles:

| DSP version | Output |
|---|---|
| Up to 2.00 (Sound Blaster) | 8-bit, DMA restarted for each block |
| Above 2.00 (later SB 2.0, SB Pro) | 8-bit, continuous DMA |
| Above 4.00 (SB16, AWE32), with `H` in `BLASTER` | 16-bit, continuous DMA |

There is no support for the PC speaker, AdLib, Tandy, Covox or native
Gravis UltraSound. Port, IRQ and DMA come from `BLASTER`. It waits forever
if no card answers at that port, which may be the freeze the readme warns
of, and its checks for missing settings never fail, as they test pointers
instead of values.

### A replacement

- **Write a new mixer** from Creative's hardware documentation, using none
  of this code, which is not GPL.
- **Start with 8-bit Sound Blaster output**, which an SB16 can also play.
  Give up after a short wait if no card answers, and play without sound.
  PC speaker effects could follow.
- **Memory is the hard part.** The 208 KB of samples do not fit beside the
  game in 640 KB. Keep them in XMS or EMS, or cut them down: at 11 kHz they
  are about half the size, and each voice takes about half the work to mix.
- **Allow fewer voices**, 3 or 4, to limit the time taken on a 286. This has
  not been measured.
- **The samples' origin is still unknown** ([Licensing](#licensing)), and
  has to be settled before they ship.

## Hardware

| | Proposed | Why |
|---|---|---|
| CPU | 286, 12 MHz or better | See below; to be measured |
| Memory | 640 KB; XMS recommended | The table above |
| Video | VGA | 256 colors, mode 13h |
| Disk | About 1.5 MB | The data is 1.1 MB |
| Input | Keyboard; mouse optional | The menus have hotkeys |

The game redraws the whole screen about 12 times a second at its default
speed: 82 ms a frame. Copying 64,000 bytes to the screen takes a 4.77 MHz
8088 at least 170 ms, before any drawing, so **an 8088 is ruled out**
without a new renderer. On a 12 MHz 286 the copy should take some 15-20 ms.

The code can still be compiled for the 8086, so that a V30 or a fast XT
clone may try it.

## The alternatives

| | For | Against |
|---|---|---|
| **16-bit** (recommended) | Uses libc16; keeps dist16's rules; runs on a 286 | Most work; memory is tight |
| 32-bit, DOS extender | Runs today; not constrained by the conventional-memory ceiling | 386 and 4 MB; the questions below |
| The 1998 `glad.exe` | No work | Contains the non-GPL mixer and needs DOS/4GW: **cannot be shipped** |

**The 32-bit build is not an automatic fallback.** It would need its own
feasibility and policy decision. These have to be settled before
committing to it:

- **The runtime.** It contains Open Watcom's C and C++ runtime. Whether
  that may be shipped in a GPL program has not been established, and dist16
  refuses it. libc16 is 16-bit only, so the other way is a 32-bit library
  that does not exist.
- **The extender.** CauseWay says it is public domain. Its license, its
  source, and how it behaves on GR-DOS with memory managers and on real
  machines all need checking.
- **GR-DOS's policy.** dist16 refuses programs that need a DOS extender. It
  does not check games for that at present, which is not the same as
  allowing it.
- **The same licensing gate** applies.

It would still be limited by the machine's memory: with 2 MB it does not
work.

| Extender | 4 MB | 2 MB |
|---|---|---|
| DOS/4GW | Works (the menu also at 3 MB) | "not enough memory" |
| CauseWay | Works | Menu, then crashes loading a level |
| DOS/32A | Works, with wrong colors | Black screen |

## Package

`GLAD.EXE` is the historical name, so the proposed names stand.

```text
GLAD.BAT               GLAD\GLAD.EXE %1 %2 ... %9
GLAD\GLAD.EXE
GLAD\GRAPHICS.001      809 KB
GLAD\LEVELS.001        303 KB
GLAD\OUR.PAL
GLAD\GLAD.HLP  START.TEX
GLAD\README.TXT
GLAD\GLAD.LIC          the GPL, the same text as LICENSE
GLAD\COPYING.TXT       credits, and libc16's and libkitchen16's licenses
GLAD\PROVENAN.TXT      where each data file comes from
```

This is far below dist16's size limits. Two changes are needed for it:

- The original looks for its files in the current directory, then where
  `GLAD.CFG` says. The port should look beside `GLAD.EXE` and need no
  `GLAD.CFG`.
- It exits with status 0 on errors. The port needs real exit statuses, and
  a `/?` that prints the version and exits, for the CF smoke test.

The source is released as Sopwith's is, with `dist16.source` naming
`glad-VERSION-src.tar.gz`, libc16 and libkitchen16.

## Saves and GRSAVE

| File | What |
|---|---|
| `SAVE0.GTL` | The current team, rewritten as you play |
| `SAVE1.GTL` to `SAVE10.GTL` | Saved teams |
| `KEYPREFS.DAT` | Keys and options of each player |

All are written to the current directory today. In the port they go in
`%GRSAVE%\GLAD`, created when first needed, or beside `GLAD.EXE` if
`GRSAVE` is unset or empty. If it is set but unusable, the game says so and
exits with status 1 before changing the video mode, as Rogue does.

The game also loads levels from loose `.FSS` and `.PIX` files. It should
look for those in `%GRSAVE%\GLAD` too. The level editor (`scen.cpp`) is a
separate program, left for later.

## Plan

Sizes are relative to the Sopwith port.

| | Milestone | Size |
|---|---|---|
| 0 | Evidence for the licensing gate. Asking FSGames comes first, as it may take long | Small, but not in our hands |
| 1 | **Prototype:** the C++ support in `src/cxx16/`, with its tests; then the 16-bit game linked, drawing and playing. Not released | As big as Sopwith |
| | *Decide, by the criteria below* | |
| 2 | **MVP:** every level, sprite cache, GRSAVE, exit statuses, package, CI. **Release 0.01 only if the gate is passed** | Bigger than Sopwith |
| 3 | GR-DOS integration, in its own ticket | Small |
| 4 | Later: [sound](#a-replacement), the editor | Medium |

### Success criteria for milestone 1

Set before the work starts, so that the result decides. **Every row must
pass** to go on to milestone 2. Changing a number later needs a reason,
recorded here.

| | Pass |
|---|---|
| Conventional memory | Plays every test level with 550 KB (563,200 bytes) free before it starts, and at least 16 KB of heap left at the peak |
| `DGROUP` | At most 60 KB, with at least 4 KB of stack never touched |
| No leak | After ten rounds of menu, level, menu: the same free total, to within 1 KB, and the largest free block no smaller than after the second |
| Frame rate, 286 at 12 MHz, 16-bit VGA | `SCEN1` and `SCEN18`: 10 a second on average. `SCEN30`, `SCEN88`: 8, and never below 5 over any second |
| Simulation rate | The same numbers, as the game does one step a frame. The original does 12.1 at its default speed |
| Disk, without XMS | In five minutes' play, after the first ten seconds: no pause over half a second, and at most six sprite loads a minute |
| Disk, with 512 KB of XMS | No reads after the level has loaded. The frame rates above hold with and without XMS |
| Gameplay | Five minutes in each of `SCEN1`, `SCEN13`, `SCEN18`, `SCEN30`, `SCEN88` and `SCEN303`, with a full team, fighting, summoning and using specials; and `SCEN303` with four players. No crash, failed allocation or missing sprite |
| C++ support | Its tests and the link map check pass |

Loading a level is not enough for any of these. Frames, memory and disk
reads are counted by the program itself, in a test build, while it replays
recorded keys with a fixed random seed. Speed counts only from a real 286,
or from 86Box emulating one, which models its timing; DOSBox-X does not.

The levels: `SCEN88` has the most objects, `SCEN30` the most sprites and
the biggest map, `SCEN13` and `SCEN18` are next, `SCEN303` is the largest
multiplayer one, and `SCEN1` is where everyone starts.

A Win16 version is possible later: game logic and screen access are already
mostly separate, in `video.cpp` and `int32.cpp`. It should not shape the
MVP.

## Risks

| Risk | Likelihood | Answer |
|---|---|---|
| Big levels do not fit, or reload too often | Medium | Milestone 1 plays the worst ones, against set limits |
| Too slow on a 286 | Medium | Smaller view (the game has the option); raise the minimum to a 386SX |
| FSGames cannot be reached | Medium | Look for their own archived statement. **Without one, no public release** |
| A file turns out not to be FSGames' | Medium | The gate; only listed files are packaged; sounds left out |
| Old bugs: leaks, overruns | High | Snowstorm found several. Use OpenGlad's fixes as a checklist |

## Tests

- **Same as the original:** scripted keys and a fixed random seed, with
  screens compared with the 32-bit build, as Sopwith's golden tests do.
- **Every level:** load each of the 54 in `LEVELS.001`, and report peak
  memory.
- **Little memory:** with and without XMS, and too little to start, which
  must give a message and not a crash.
- **GRSAVE:** default, other, unset, empty and unusable; then save, run
  `deploy-cf update` and reload.
- **Package:** `CALL GLAD /?` from `C:\GAMES` and `D:\MOVED`, checking the
  text, the exit status and the directory afterwards.
- **Real machines:** a 286 with VGA, and a 386 or 486. Four players on one
  keyboard has to be tried on a real keyboard.

## Repeating the experiments

[experiments](../experiments/README.md) has the scripts, the exact patches,
the sound stubs, the pinned compiler and libraries, what each script last
wrote, and what each does not show.
