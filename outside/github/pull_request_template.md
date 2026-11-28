**Run:** OR-00N (its claim issue: #)

- [ ] Only `runs/OR-00N/` is changed. A header change in `include/` is its own commit, with one line of reason per change
      (the retail evidence: a member offset, a class size, a vtable slot).
- [ ] The output of `python tools/check_run.py OR-00N --exe ...` (the whole table) is pasted below.
- [ ] `python tools/check_clean.py` printed `clean`: nothing of the game is in this pull request (no exe, no bytes copied
      from it, no disassembly listings, no compiler files, no Tribes files other than the run's file).
- [ ] No bytes are forced with `__emit__` or inline assembler, and nothing changes what the game does.
- [ ] What I tried is written below, also what did not work, with the rough time (and tokens, if an AI assistant helped).

**The statement** (RETURN.md):

> I own a legal copy of Starsiege. I give the Starsiege reconstruction project permission to use this work in the project.
> I understand that the licence of the project is to be decided by the project owner before anything is published.
> Credit me as: <your handle>.

**check_run output**

**What I tried**
