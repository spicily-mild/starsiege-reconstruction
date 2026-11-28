# Sending a run back

Send a pull request against this repository (or attach a patch to the run's issue) with:

1. **The file**: `runs/OR-00N/code/<file>.cpp` as you left it. Mark every change from the starting text that reflects what retail
   1.000 shows with a short comment (`// retail 1.000: ...`, with the address when it helps). A name you made up is marked as a
   guess with a confidence (`// GUESS 0.4`).
2. **Header changes**, if any, as a separate diff of `include/` with one line of reason per change (which retail evidence: a member
   offset, a class size, a vtable slot). The project reviews header changes on their own, because a header reaches every file.
3. **The check output**: `python tools/check_run.py OR-00N --exe ...` (the whole table) from your last state.
4. **What you tried**: the spellings and ideas that did not move the first difference (a variants file is fine), and your best idea
   of why. This is wanted even when the goal is not met.
5. **Rough cost**: time spent, and tokens if an AI assistant did part of the work.
6. **The statement** (copy it into the pull request or issue):

   > I own a legal copy of Starsiege. I give the Starsiege reconstruction project permission to use this work in the project.
   > I understand that the licence of the project is to be decided by the project owner before anything is published.
   > Credit me as: <your handle>.

Never include the exe, bytes or data copied from it, disassembly listings, or any compiler file.

## What happens then
The project copies your file into its tree, rebuilds it with the same compiler and flags, and relinks the whole game. If the relink
is identical to retail, the run is confirmed: it goes into the project's relink and its records with your handle. If the function
is exact but the relink is not (for example its data or a header change moves something elsewhere), we say what failed and the run
stays open. We do not accept a change that alters what the game does.
