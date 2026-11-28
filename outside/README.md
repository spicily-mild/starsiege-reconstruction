# Starsiege reconstruction: outside runs

This repository holds small, self-contained tasks ("runs") of a reconstruction of **Starsiege** (Dynamix, 1999), the retail
1.000 CD build, written in C++ for the original compiler, **Borland C++ 5.02**. The goal of the project is C++ that compiles to
code **byte-identical** to the retail exe, function by function, so that the whole game can be relinked from it. Everything here is
a *reconstruction*: names, structure and code are worked out from the program's behaviour and from the shared engine of the
same studio's *Tribes* (whose source was published as TribesRebirth). It is not recovered or leaked source, and a name in it is a
guess unless it is marked otherwise.

The project checks every result with a full relink of the game on its side. A run is done when every function of its goal compiles
to the same bytes as retail at its retail address.

## The rules (as for other decompilation projects)
1. **Bring your own legal copy** of Starsiege (the 1.000 CD exe; `SETUP.md` gives its sha256) and of Borland C++ 5.02. Neither is
   in this repository and neither may ever be added.
2. **Nothing of the game is published here:** no exe, no bytes copied from it, no data files, no disassembly listings or dumps,
   no decompiler output. A short instruction quoted in a comment as evidence (`// retail keeps this in ebx`) is fine.
3. **No Tribes source in this repository.** Clone TribesRebirth yourself at the commit `SETUP.md` names, into `tribes/` (ignored
   by git); a run names the Tribes file to start from. Our headers in `include/` are the Tribes headers changed to their 1999 form
   (with a comment at each change) plus the headers of the classes Tribes does not have.
4. **Do not change retail behaviour.** The target is the 1.000 exe as it is, bugs included. A fix belongs to a later stage.
5. This is a private, invite-only repository: do not share its contents outside it.

## How a run works
1. **Claim** a run: open an issue named after it (`OR-003: claim`), so two people do not work on the same one. The list of runs
   and their state is the table below; a run's card is `runs/OR-00N/CARD.md`. Work on a branch named `OR-00N-<your handle>`;
   never push to `main`.
2. **Work** it: read the card, then `tools/check_run.py` (compile + compare with your exe), `tools/try_variants.py` (try several
   spellings at once) and `tools/sources.py` (where a name is declared in our headers and your Tribes clone). Start with
   `runs/EXAMPLE`: it is solved, and every function must read EXACT with your setup before any other result can be trusted.
3. **Check** locally: `python tools/check_run.py OR-00N --exe PATH` prints `GOAL MET` when the run's functions are exact.
4. **Send back** a pull request (or a patch in the issue) as `RETURN.md` describes: the file, any header change as its own diff
   with the reason, the check output, what you tried. Run `python tools/check_clean.py` first: nothing of the game may go out.
5. **Confirmation:** the project copies the file into its tree, rebuilds and relinks the whole game. Only that full relink confirms
   a result (a function can be exact alone and still break the link, e.g. through its data). We answer in the issue.
6. **Credit** is by the handle you choose, in the project's records and in this repository's table.

A run that ends at its stop rule (two rounds of variants that do not move the first difference) is still worth sending back: what
you tried saves the next person the same work.

## The runs of this package
| run | kind | file | goal | bytes |
|---|---|---|---|---|
| EXAMPLE | solved example | `m_random.cpp` | all 5 functions (already exact) | 568 |
| OR-001 | Tribes back-port | `simGuiBulletSimpleText.cpp` | 5 functions, 0x4be558-0x4be860 | 776 |
| OR-002 | Tribes back-port | `grdMipMake.cpp` | `gridCreateMipMap` 0x5e3df0 | 580 |
| OR-003 | stuck function (register allocation) | `SaveGame.cpp` | `SaveGame::loadSlotFile` 0x556b4c | 327 |
| OR-004 | stuck function (an inline) | `simGuiHeadAnimate.cpp` | `GuiHeadAnimate::onRender` 0x502418 | 524 |
| OR-005 | stuck function (a stack slot) | `guiCellList.cpp` | `GuiCellList::onRender` 0x4e75b4 | 236 |

## Layout
    README.md SETUP.md RETURN.md   this, the setup, what to send back
    include/                       the project's headers (searched before the Tribes headers)
    runs/<run>/CARD.md             the task: goal, functions, what is known, what was tried, the stop rule
    runs/<run>/functions.json      the retail functions of the run: address, extent, symbol, guessed name and confidence
    runs/<run>/code/<file>.cpp     the file you work on (a back-port: copy it from your Tribes clone first)
    tools/                         check_run.py, try_variants.py, sources.py, check_clean.py (Python 3, capstone)
    docs/BORLAND_QUIRKS.md         the project's notes on how Borland C++ 5.02 turns source forms into code (script and table
                                   names in it are the project's internal tools; the ones here are in tools/)
    .claude/skills/outside-run/    instructions for working a run with Claude Code
    tribes/, build/                yours, ignored by git: the Tribes clone and the tools' output

Licence: to be decided by the project owner before anything is published. Until then the contents are shared only with the
people invited here, and returned work is used as `RETURN.md` says.
