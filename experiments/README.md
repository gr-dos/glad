# Experiments

What [the investigation](../docs/INVESTIGATION.md) measured, and how to
repeat it. None of this is the port. On Linux, from the repository's root:

    experiments/fetch           # pinned inputs into build/, checked by SHA-256
    experiments/build32         # the original, rebuilt as a 32-bit program
    experiments/run32 NAME EXE [MB [GR-DOS-FLOPPY]]    # play it, with screenshots
    experiments/trial16/build   # the 16-bit compile and link: results/trial16.txt
    experiments/inventory       # the data: results/inventory.txt, levels.txt

`fetch` gets OpenGlad 0.1, the Open Watcom snapshot of 1 October 2026 that
libc16 1.00 pins, libc16 1.00 and libkitchen16 0.04.

| File | What |
|---|---|
| `32bit.patch` | Every change to the source for the 32-bit build, including the timer mode QEMU needs |
| `stub32/` | Stand-ins for the sound library, which is not GPL |
| `trial16/16bit.patch` | The changes for the 16-bit trial |
| `trial16/include/cxx16.h` | The C++ wrapper of libc16's headers, and the few functions libc16 lacks |
| `results/` | What the scripts last wrote |

The patches are against the source with LF line ends, without the level
editor. They contain parts of Gladiator's source, so they are under its
license, the GPL.

## Runs of the 32-bit build

January 2027, DOSBox-X 2026.01.02, 386 at 20,000 cycles, `run32`:

| Program | Memory | DOS | Result |
|---|---|---|---|
| `GLADOLD.EXE` (1998) | 4 MB | DOSBox-X | Plays the level |
| `GLAD4G.EXE` (DOS/4GW) | 4 MB | DOSBox-X | Plays the level |
| `GLADCW.EXE` (CauseWay) | 4 MB | DOSBox-X | Plays the level |
| `GLADCW.EXE` | 2 MB | DOSBox-X | Shows the menu; crashes loading the level |
| `GLADOLD.EXE` | 4 MB | GR-DOS `4d65789` | Plays the level |
| `GLADCW.EXE` | 4 MB | GR-DOS `4d65789` | Plays the level |

Done earlier by hand, with an Open Watcom snapshot of 20 October 2026, and
not scripted: DOS/4GW at 2 and 3 MB, DOS/32A, and GR-DOS in QEMU.

## Limits

- **`run32`** shows that the program starts and plays one level for a few
  seconds. The screens are compared by eye. It says nothing about speed.
- **`trial16`** makes a program that cannot run: its assembly is removed,
  the screen buffer and collision map are never allocated, and some symbols
  are undefined. Its sizes will change. It shows that the code compiles,
  what is missing, and roughly how big the fixed part is.
- **`levels.txt`** finds a level's objects by pattern, not with the game's
  loader. It counts what the level places or generates, not the player's
  team or what is summoned.
- **`inventory.txt`** can show that a file is a copy of one a player sent.
  It cannot show who made a file.
- **Nothing measures** heap use while running, fragmentation, or speed.
