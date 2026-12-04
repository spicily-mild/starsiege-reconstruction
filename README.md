# Starsiege reconstruction

A reverse-engineering project on *Starsiege* (Dynamix, 1999; built with Borland C++ 5.0x for Win32). The goal is C++ source that
compiles with the original toolchain to a byte-identical copy of the retail 1.000 executable, to preserve the developers' work.

## What this is, and what it is not
- Everything here is a **reconstruction**: names, class layouts, structure and newly written C++ that compiles to the same bytes as
  the retail program. It is **not** the original source code. Names that are not confirmed by the game's own strings or scripts
  are guesses, marked with a confidence number.
- The branch `main` holds the analysis tools (`scripts/`, `tools/`), the findings (`docs/`) and the result tables (`tables/`).
- The branch `recon` holds the C++ reconstruction itself. Much of the engine code there is based on the *Starsiege: Tribes*
  source of the same engine and keeps its notices.

## Copyright
*Starsiege* and *Starsiege: Tribes* and their source code are the property of their rights holders (Dynamix, Inc. and its
successors). Files carrying a Dynamix copyright notice, and files derived from them, remain theirs. No game executable, game data,
compiler or retail binary is part of this repository: to use the tools you need your own copy of the game.

No licence has been chosen yet for the project's own work (tools, documents, tables).
