# Setup

You need four things, all your own: the game exe, the compiler, Python, and a Tribes clone. Then run the solved example.

## 1. The exe (Starsiege 1.000, the retail CD)
`Starsiege.exe` as the retail CD installs it, with no patch applied: 3,442,688 bytes, built Feb 20 1999. On disc 1 it is packed
inside `SETUP\DATA1.CAB` (an InstallShield cabinet), so install the game from the CD and take the file from the install folder; if
you ever patched that install (1.003, 1.004, a community patch), install again from the CD. Its sha256:

    42569d3408848481f994cf7684135d18a286a33554845d574e326711b8a8a298

Any other build (the 1.003/1.004 patches, demos, community builds) has another hash and is refused by `tools/check_run.py`.
Keep the exe outside this repository and pass its path with `--exe`. The tools read only code bytes from it, locally.

## 2. Borland C++ 5.02
The stock 5.02 release (bcc32 5.2). Its `BIN\BCC32.EXE` has sha256

    69c0ac63d34cdf9c73566d81e92189c68ca17923bd890197c8a80bdd7b6f197f

`check_run.py` warns when yours differs (a patched or another 5.0x compiler may give other code). Its `BIN\BCC32.CFG` must name the
INCLUDE folder of the install (the installer writes `-IC:\BC5\INCLUDE` and `-LC:\BC5\LIB`).
- **Windows:** install it anywhere; `--bcc C:\BC5\BIN\BCC32.EXE` (the default) or `set BCC32=...`.
- **Linux (or macOS) with Wine:** a dedicated prefix is easiest: `WINEPREFIX=~/.wine-bc5 winecfg` once, then the Borland folder as
  `~/.wine-bc5/drive_c/BC5` (the default `--bcc` is `~/.wine-bc5/drive_c/BC5/BIN/BCC32.EXE`; the prefix is taken from that path).
  `wine ~/.wine-bc5/drive_c/BC5/BIN/BCC32.EXE` must print the Borland banner. A wrapper script can be given as `--bcc` instead.
- Installed elsewhere than `C:\BC5`: the math.h shim needs to know where the real header is: `--bc5-dir D:\Borland\BC5` (worked
  out from `--bcc` in most cases).

The flags are fixed in `tools/sslib.py` (the Tribes makefile's set without `-v`, calibrated by the project against retail):

    -5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE -DBORLAND -DSTRICT -DEXPORT= -DWIN32

`-pr` (register calling convention: eax, edx, ecx, then the stack), `-k-` (no standard stack frame where not needed), `-O2`,
`-5`, `-x-` and `-a4` are pinned by the calibration; `-v` (debug information) changes the code and was not used for retail.

How a file is compiled (as the project's pipeline does it, so do not change it):
- from the run folder, with the file given as `code\NAME.cpp` (Dynamix's makefiles did this; `__FILE__` texts depend on it);
- include order: `build/shim_inc` (a math.h that adds `powf`, missing from BC5.02), `include/` (the project's headers),
  `build/gen_inc` (the `*.strings.h` headers, made by the tools from your Tribes clone's `*.strings.cs`), then every `inc` folder
  of `tribes/darkstar` (except Tools, 3DMax, obsolete and Unused folders), `tribes/program/inc` and `tribes/darkstar/Dgfx/glide`,
  sorted by path.

## 3. Python
Python 3.10 or newer with capstone: `pip install capstone`. Nothing else.

## 4. The Tribes source (TribesRebirth)
Clone it into `tribes/` inside this folder (ignored by git), at the commit the project uses:

    git clone https://github.com/AltimorTASDK/TribesRebirth tribes
    git -C tribes checkout 1105fd0890c19c13f816b91e51b9cf0658ffc63c

Elsewhere: `--tribes DIR`. Its source is copyrighted: read it, copy a file into a run as the card says, but do not commit Tribes
files into this repository except the run's file you are reconstructing.

## 5. Check the setup
    python tools/check_run.py EXAMPLE --exe PATH/Starsiege.exe

must print `5 functions, 5 EXACT/CALLS, 0 to fix` and `GOAL MET`. If not: the compiler (hash, BCC32.CFG), the Tribes commit or the
Python version is the first suspect. The first run takes longer (it writes `build/gen_inc`).

## Never commit
The exe, any compiler file, `build/`, objects (`.obj`), logs, disassembly output, or anything else taken from the game.
`.gitignore` covers the usual ones; look at `git status` before every commit.
