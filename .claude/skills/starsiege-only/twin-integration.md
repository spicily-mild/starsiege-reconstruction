# Integrating twin runs into the relink (recipe; seventeenth session, 2026-11-20; moved here from work/twins/integrate.md on 2026-11-20, which was not backed up)

Input: `work/twins/classes.csv` (from `scripts/twin_classify.py`), rows with `cls` = A (no string literals, no vptr stores).
Each row is a RUN: `n` consecutive retail functions starting at `addr`, `bytes` long, all already SAME-SHAPE in a twin job.
Goal per run: one partial file that swaps into the retail relink, i.e. `tools/check_state --full` prints `ALL CHECKS PASSED`.
Worked example (done, read it first): `recon/simgui/code/simGuiHudButton_p1.cpp` (run 0x50aab4).

## Steps for one run
1. Find the twin code: `grep -n "0xADDR" work/twins/results.csv` gives the job of each function (the LAST row for an address is the
   one that counts); the code is in `recon/twins/<job>.cpp` (for left1 also `recon/twins/left1_left1_j0*.cpp`), search for the address
   in a `// 0x...` comment or the guessed name. The run's functions: `python3 -I -c "import csv;[print(r['addr'],r['size']) for r in csv.DictReader(open('tables/match_status.csv')) if 0xSTART<=int(r['addr'],16)<0xSTART+BYTES]"`.
2. Write `recon/twins/int/code/<Class>_<addr>.cpp` (Class = the guessed class, addr without 0x). It holds ONLY the run's functions, in
   retail address order, plus the minimal declarations they need (copy them from the twin file). First lines: a comment
   `// Reconstruction (partial file, twin integration). Retail 1.000 0xSTART-0xEND (N functions, B B, no _DATA).`, where the code came
   from (job, twin_verify), and `// Class, member and file names are GUESSES (confidence 0.3).` No inline asm, no __emit__.
   No virtual function may be DEFINED in the file (it would emit a vtable); declaring virtuals in a helper struct used for calls is fine.
   No string literals, no static data.
3. Calls: `.venv/bin/python -I scripts/twin_calls.py 0xSTART BYTES` lists every call target, whether it is in a swapped file and its
   real name there (after step 4 run it again with the object as 3rd argument, `work/m4/<Class>_<addr>.obj`: it WARNS when your class
   name is a real class with code elsewhere; rename yours then, e.g. add a G suffix: a collision makes the relink send the real
   class's vtable slots to your functions). Details for every call target T:
   - if T is inside a swapped file (`python3 -I -c "import csv;print([r['file'] for r in csv.DictReader(open('tables/split_verified.csv')) if int(r['text_start'],16)<=0xT<int(r['text_end'],16)])"`
     prints a file), the callee MUST be declared with its real name and exact signature: find it with
     `grep -i " 0001:00XXXXXX " work/retail_relink/x.map` where XXXXXX = T - 0x401000 in hex, 6 digits (example: 0x5c0c30 -> 1BFC30),
     and its mangled form with `strings -a work/m4/<object>.obj | grep NAME` (mind `const`, `long` vs `int`, `&` vs `*`, namespaces).
     Declare that class/namespace minimally with the real names so that your object's external has exactly that mangled name
     (check: `strings -a work/m4/<Class>_<addr>.obj | grep NAME` after step 4).
   - if T is not in a swapped file, any name works (keep the twin's).
   Indirect calls (`call dword ptr [reg+N]`) need nothing.
   BYTES: use the real sizes (`bytes` in classes.csv is the sum of the twin jobs' sizes; the status table's sizes are too large).
4. `cd work && ../.venv/bin/python -I ../scripts/port_file.py recon/twins/int/code/<Class>_<addr>.cpp --all` : every function EXACT or
   CALLS and a `WHOLE` line. If port_file says UNPLACED only because the bytes occur several times in retail (funcdiff 100%), add the
   swaps line by hand instead of --apply: `echo "recon/twins/int/code/<Class>_<addr>.cpp <addr-without-0x>" >> tools/swaps.txt`. If not WHOLE or a function differs: fix (2 tries), else delete the file and record `skip` (step 6).
5. `cd work && ../.venv/bin/python -I ../scripts/port_file.py recon/twins/int/code/<Class>_<addr>.cpp --apply` (adds the swaps line), then
   from the repo root `tools/check_state --full > work/check_full.log 2>&1; tail -2 work/check_full.log`.
   - `ALL CHECKS PASSED`: done.
   - otherwise `python3 -I scripts/relink_triage.py 2>&1 | grep -E "Unresolved|<Class>_<addr>|differ inside" | head`:
     an `Unresolved external` names a callee whose mangled name is wrong (step 3); fix and rerun once more.
     Still failing: remove the line you added from tools/swaps.txt
     (`sed -i '\#recon/twins/int/code/<Class>_<addr>.cpp#d' tools/swaps.txt`), delete the file, rerun `tools/check_state --full` until
     ALL CHECKS PASSED again, record `skip`.
   If check_state fails with NO change of yours (this PC flips bits now and then), run it once more before investigating.
6. Append one line to `recon/twins/integrate_results.csv`: `addr,n,bytes,verdict,checks,note` (verdict `swapped` or `skip`; checks =
   number of check_state runs; note = one short cause for a skip).

Rules: write only `recon/twins/int/`, `tools/swaps.txt` (your own lines) and `recon/twins/integrate_results.csv`. Never edit other recon
files, recon/include, tools/ scripts, docs/. Never leave tools/swaps.txt in a state where `check_state --full` fails: end every run with
ALL CHECKS PASSED. Never run any exe. Never commit (the lead commits).

## Lessons from batches 1-3 (2026-11-20)
- A function that callers in swapped files (or retail objects) reference BY NAME needs that name: an `Unresolved external` naming
  your function means its caller uses another name; fix it in your file (0x6261bc is really GFXGlideDevice::create). If two callers
  use two different names for it (0x4e7718), skip it.
- funcdiff/port_file "identical" hides call-target and vtable-slot differences; only the relink decides.
- A switch whose case blocks come out in another order: reorder the case lines to the retail block order (0x443a4c, 0x44cc30).
- C library calls: declare them `__cdecl` (stricmp). Win32 handles: `struct HWND__ *` for the mangled name.
- Retail inline strcpy (repne scasb + rep movsd) is the Borland intrinsic: `#pragma intrinsic strcpy` may be needed (0x5649a4 skipped).
- Two of your files must not define the same class::member: rename one class (G suffix).
- A twin_calls.py class WARNING needs a rename only when the relink fails (the TSControl case: a real class whose vtable slots got
  routed to your function). Guessed classes shared by several of your files, with no virtual defined, pass: leave them (batch 4).
