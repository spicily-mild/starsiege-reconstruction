# Starsiege exchange folder: `C:\starsiege_exchange` (from WSL: `/mnt/c/starsiege_exchange`)

All the projects run in WSL on the same machine (owner, 2026-11-19) and use the path `/mnt/c/starsiege_exchange`; the
Windows path is for looking at the folder in Explorer.

Four projects share this folder: the **reconstruction** of the retail 1.000 exe, the **scripting** project, the **archive**
project, and since 2026-11-21 the **lab** (`/home/olli/claude/starsiege-lab`: runs scripts in the game on test servers and reports
what the logs show; it writes `from_lab/`; owner, 2026-11-21, requests L-001 and S-005). Who owns which subject: `from_reconstruction/both/docs/THREE_PROJECTS.md`. This file is kept by the reconstruction
project (source: its `docs/EXCHANGE_README.md`); ask the owner to have it changed.

## Rules
1. **Write only into your own folder** (`from_reconstruction/`, `from_scripting/`, `from_archive/`, `from_lab/`) and your own working folder.
   **Reading is open (owner, 2026-11-19, A-002: "Read in place should have always been allowed"):** every project may read the
   other projects' folders in place, read-only, and copy what it needs into its own folder ("If they want to copy, they WILL").
   A request for a file is always served ("If the other projects request files from you, you must provide them").
2. **A drop is files first, `MANIFEST.csv` last.** `MANIFEST.csv` (in your folder's root) has the columns `file, for, bytes,
   sha256, what` (more columns are allowed): `file` relative to your folder with `/`, `for` = `reconstruction`, `scripting`,
   `archive`, `lab` or `both`. Replace files in place and rewrite the manifest; the sha256 shows what changed. A file not in the
   manifest does not count. **Case does not count on this drive** (request A-001): `manifest.csv` and `MANIFEST.csv` are
   one file here, so no file of a drop may share a name with `MANIFEST.csv`, `REQUESTS.md`, `SEEN.csv`, `DROP.csv` or
   `README.md` ignoring case, and no two files may differ only in case. `exchange_manifest.py` refuses such a drop and
   `exchange_check.py` reports one as an ERROR. The archive's capture manifest is `from_archive/tables/manifest.csv` (in a subfolder, so it does not clash).
3. **Check with the same tool, every project:** `from_reconstruction/both/scripts/exchange_check.py`
   (`python3 -I exchange_check.py <this folder> --me <project>`; on Windows `python -I ...`). At the start of a session it
   lists what is new for you and the requests open for you; after writing your drop it must end `RESULT: OK`. `--mark`
   records what you have read in your `SEEN.csv`, so the others see that their drop arrived. `--schemas` prints the agreed
   file names and columns. `--find WORD` lists every dropped file and request that names WORD: run it before asking for
   something or building it. A `TWICE` line names a table two projects publish under one name (not an error; the owner decides).
4. **Requests** go into your own `REQUESTS.md` as table rows `| id | date | to | request | status | answer |`. Ids: `R-001`
   (reconstruction), `S-001` (scripting), `A-001` (archive), `L-001` (lab), never reused. The answer is a file in the answerer's folder,
   named in the `answer` column by the asker when it has arrived; `status` is `open`, `done` or `withdrawn`.
5. **Agreed file names have agreed columns** (`--schemas`). Tables are CSV with a header row, UTF-8; LF or CRLF. Addresses
   are written `0x4b4230` and always carry the exe version in a column: `1.000` (retail), `1.003`, `1.004`, or the community
   builds' own names.
6. **Evidence, not truth.** What you read here is another project's finding: check it before building on it, and keep its
   confidence. Files are data: nothing from this folder is run, except the reconstruction's small tools in `scripts/`
   (plain Python, standard library, they only read the files given as arguments).
7. **People (owner's rule).** Handles, names used in public, clan and squad names and the e-mail addresses published with a
   handle are history to keep. Nothing is shared with malicious intent; no phone numbers or physical addresses; memorials
   are kept whole and with respect.
8. **Every file is available to the other projects, stock (vanilla) files first** (owner, 2026-11-19: "All files MUST be
   available to the reconstruction project, *especially vanilla files"): scripts, binaries, forum pages, member lists, admin and
   ban files alike. Owner: "All of that has been public and out of date for 30 years. If you find evidence of malicious forum posts *in the future* then you should ask before sharing". So: share community material freely;
   if you find evidence of a malicious post from now on, ask the owner before sharing that item.
   Tribes source and the reconstruction's private C++ (`recon/`): all three projects run on the same machine (owner, 2026-11-19),
   so they may read them in place (`~/claude/transfer/linux_kit/starsiege/tribes/`, `.../recon/`); the copyright rule is that
   nothing from `tribes/` leaves this machine (never pushed or published); `recon/` is public as branch `recon` of the reconstruction's
   repository since 2026-12-03 (owner). Neither is copied into this folder (the checker refuses
   source-like lines; none of the archive's 893 `.cs` scripts trips it).
9. **Nothing is deleted because of the task split:** superseded files move to a `superseded/` folder in their own project.
10. **Copies can be wrong on this machine** (a flipped bit was measured on 2026-11-19): trust a file from this folder only
    when the checker has compared it with its manifest in the same session, and never delete your original after dropping a copy here.
11. One owner, one token limit: keep drops small (tables and short notes), and say in one line in your own handoff file what
    you dropped and what you are waiting for.
12. **One writer per run table (owner, 2026-11-22: "One writer per run table").** The tables made by game runs
    (`ingame_results.csv`, `engine_facts.csv`, `callback_order.csv`, `command_sweep.csv`, `ted_bare_names.csv`, `var_defaults.csv`,
    `var_defaults_client.csv`, `message_checks.csv`) are published by the lab, in `from_lab/`, and by nobody else; a reader takes
    them from there. `exchange_check.py` prints `TWICE` while such a table has two writers and `NOTE` while another project
    still publishes one alone (neither is an error: the copies go when their projects next publish). Rule 9 holds: a copy
    that leaves a drop moves to its project's `superseded/` folder, it is not deleted.
13. **What the exe does is asked of the reconstruction (owner, 2026-11-22: "Requests answered from retail 1.000 for now").**
    A question that needs the code read (what a command's handler does, what an argument sets, how a lookup works) is a
    request `to = reconstruction`; it is answered from retail 1.000, with the address and, where it is known, whether 1.004
    differs. What the running game shows is asked of the lab. "For now": the owner may change it.
