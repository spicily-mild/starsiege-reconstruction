# Moving the project to Claude Code on Linux

Written 2026-11-16. This kit (`C:\claude\linux_kit\starsiege.tar.gz`) holds every project doc,
table and script from the claude.ai project "starsiege again" (90 files), plus the Claude Code
setup: `CLAUDE.md`, `.claude/settings.json`, five teammate role definitions in `.claude/agents/`,
and `tools/` (Wine wrappers and a setup script).

## 1. Compilers to get

**Required: Borland C++ 5.02** (the full product, which includes `BCC32.EXE`, `TLINK32.EXE`,
`BRCC32.EXE`, `TDUMP.EXE`, the RTL `.lib` files and `c0w32.obj`). Install the official 5.02
patches if you have them, but **keep an unpatched copy too**, since we don't know which one
Dynamix used.

Why: the retail exe was linked by TLINK32 (PE linker version 2.25) against the 1996 Borland RTL
("Borland C++ - Copyright 1996 Borland Intl."), with no VCL. That is the BC++ 5.0x generation.

**Also useful, in order:**
1. **Borland C++ 5.01**, in case 5.02's code generation differs from what's in the exe.
2. **Turbo Assembler (TASM32) 5.x**, if the split map finds hand-written assembler modules
   (the `_m_Point3F_*` maths exports suggest some).
3. **C++Builder 1.0 or 3.0**, only as a fallback if neither 5.0x calibrates.

**Not suitable:** the free BCC 5.5 command-line tools (2000). Their RTL and code generation are too
new. They're still handy for a quick sanity check.

Getting them onto Linux: install BC++ 5.02 on the Windows PC (default `C:\BC5`), then copy the
whole `C:\BC5` folder into the Wine prefix as `~/.wine-bc5/drive_c/BC5`. The command-line tools
run under Wine without needing the installer. Use only copies you hold legally.

## 2. What to copy from the Windows PC

| from `C:\claude\…` | to `~/starsiege/…` | size / note |
|---|---|---|
| `linux_kit\starsiege.tar.gz` | unpack into `~/` (creates `~/starsiege`) | this kit |
| `builds\*` | `data/builds/` | 9 Dynamix exes + `demo_war_1.rec` (~25 MB) |
| `ghidra_export\` | `data/ghidra_export/` | 15 MB decompiled C; `scripts/gfn.py` reads it |
| `ghidra_proj\` | `ghidra/proj/` | analysed Ghidra project (reusable with Ghidra 12.2 on Linux) |
| `ss_names.tsv`, `ss_focus.txt` | `ghidra/` | Ghidra naming inputs |
| `other_starsiege_files\Starsiege_1004.exe.i64` | `data/ida/` | IDA database (v3 names applied); IDA Free has a Linux build |
| `other_starsiege_files\` (rest) | `data/archive/` | original archives, optional (large) |
| `apply_starsiege_names_v3.idc` | `data/ida/` | last IDC applied |

Not needed: `iso\`, `cd\`, `pick\`, the Python wheels and the Windows installers. On Linux, pip
installs normally.

The project exe (`Starsiege_1004.exe`, community-patched) goes in `data/builds/` too. Download it
from the claude.ai project, or copy it from the 1.004 install.

## 3. Setup steps

```sh
cd ~ && tar xzf starsiege.tar.gz && cd starsiege
sh tools/setup_linux.sh          # apt packages, Wine prefix, venv, Tribes clone, recon/ git repo
cp -r /path/to/BC5 ~/.wine-bc5/drive_c/BC5
tools/bcc32                      # should print the Borland banner and usage
git init && git add -A && git commit -m "Import from claude.ai project"   # private repo
curl -fsSL https://claude.ai/install.sh | bash   # Claude Code native installer (no Node needed)
```
Then rebuild the working state as in `docs/HANDOFF.md` §3. Put copies of the exes in `work/bin/`
and run the scripts from `work/`. The IDA list (`Starsiege_sourceAddresses.html`) and the original
`.i64` were chat uploads that were never stored in the project. Copy them over if you still have
them, because the pipeline's first step needs the HTML list.

Ghidra on Linux (2026-11-18): Ghidra 12.2 needs **Java 25** (`sudo apt install openjdk-25-jdk-headless`); unpack the release into
`ghidra/` and run `tools/ghidra_export` (retail 1.000, retail addresses). The older way: unpack Ghidra 12.2 and use `support/analyzeHeadless` with
`scripts/SSExport.java`, the same as `scripts/pc_windows/run_ghidra_export.bat` but with Unix
paths.

## 4. Agent teams

Agent teams are an experimental Claude Code feature: one lead session spawns teammates. Each
teammate is a separate Claude Code instance with its own context. They share a task list and can
message each other directly. Official guide: https://code.claude.com/docs/en/agent-teams

**Enable.** The kit's `.claude/settings.json` already sets `CLAUDE_CODE_EXPERIMENTAL_AGENT_TEAMS=1`
for this repo. Spawning teammates needs an interactive session; `claude -p` won't do it. For one
pane per teammate, install tmux, add `"teammateMode": "tmux"` to `~/.claude/settings.json`
(the default `"in-process"` works in any terminal), then:
```sh
tmux new -s ss
cd ~/starsiege && claude
```

**Roles provided** (`.claude/agents/`, usable as teammates or as ordinary subagents):

| role | owns | used from |
|---|---|---|
| `toolchain` | `tools/`, `docs/TOOLCHAIN.md` | M0: compiler and flag calibration |
| `splitter` | split map, link order, delinker | M1–M2 |
| `headers` | `recon/include/` (sole editor) | M4+ |
| `matcher` | the `recon/src/` files it is assigned | M4+, several at once |
| `verifier` | read-only; re-runs diffs | all phases |

**Starting a team.** Describe it in plain language and name the roles. For example:
```text
Create an agent team for milestone M0 in docs/MATCHING_BUILD_PLAN.md. Spawn a teammate
"tc" using the toolchain agent type and one "check" using the verifier agent type. tc
calibrates bcc32 5.02 flags on 20 verified engine functions; check re-runs every claimed
match. Use Sonnet for check.
```
Later, for matching work:
```text
Spawn one headers teammate and three matcher teammates. Assign the matchers these TUs
from tables/split_map.csv: m1 = core/stringTable.cpp, m2 = ml/m_point.cpp, m3 = ...
Each matcher edits only its own files and asks headers for header changes.
```
In the lead terminal, the up/down arrows pick a teammate, Enter opens it so you can message it
directly, Ctrl+T toggles the task list, and `x` stops a teammate.

**How to use them well here:**
- **Don't use a team for M0–M2.** Calibration, the split map and the delinker are sequential and
  touch the same files. Use one session (with subagents for side questions) or at most two
  teammates.
- **Teams pay off from M4.** Translation units are independent, so give each matcher its own
  files, keep one `headers` owner, and add a `verifier`. Start with 3–5 teammates and 5–6 tasks
  each.
- **Avoid file conflicts:** two teammates editing one file overwrite each other. Ownership is
  written into each role.
- **Pre-approve commands** to cut down permission prompts. Teammates' prompts all come to the lead.
  The kit allows `python3 -I`, `objdump`, `tools/*` and read-only git, and blocks `git push`.
- **Quality gate:** once `tools/ssdiff` exists, add a `TaskCompleted` hook that runs it. A hook
  exiting with code 2 refuses the completion and sends its feedback to the teammate. See the hooks
  docs for the input format.
- **Limits:** one team per session; teammates can't spawn teams; `/resume` doesn't bring back
  in-process teammates (ask the lead to spawn new ones); tokens scale with the number of
  teammates.

## 5. What changes after the move
- The claude.ai project stops being the store. `docs/` and `tables/` in the git repo replace it,
  and `CLAUDE.md` carries the rules that used to live in `HANDOFF.md` §1.
- The computer-use steps (IDA, batch files) are no longer needed: Claude runs Wine, Ghidra and the
  scripts directly.
- Network and package installs are available, so the "stdlib only" workarounds are optional.
