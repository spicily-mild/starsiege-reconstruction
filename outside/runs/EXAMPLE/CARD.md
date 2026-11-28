# EXAMPLE: a solved run (`m_random.cpp`, in the project's relink since 2026-11-28)

**Use it first** to check your setup: every function must read EXACT. If one does not, the compiler, its flags, the include
order or your Tribes clone differ from the project's, and no other run's result can be trusted until this one passes.

    python tools/check_run.py EXAMPLE --exe PATH/Starsiege.exe [--bcc PATH/BCC32.EXE]

Expected: `m_random.cpp: 5 functions, 5 EXACT/CALLS, 0 to fix` and `GOAL MET`.

## What it was
The Tribes file `darkstar/Dgfx/code/m_random.cpp` (the random number generator `Random`), retail 0x645878-0x645ab0. It became
exact with one difference: retail 1.000 calls `log(2)` (a double call) where the Tribes file has `logf(2)`. That is what a back-port usually looks like:
the Tribes text, a few retail differences, each with a comment saying what retail 1.000 shows.
