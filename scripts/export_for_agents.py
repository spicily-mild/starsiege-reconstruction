#!/usr/bin/env python3
"""Build the cleaned export set for the two other agents (archive, scripting): docs/THREE_PROJECTS.md §5.

Usage (repo root): python3 -I scripts/export_for_agents.py OUTDIR [--list]
  OUTDIR   where the set is written. Default practice: a preview under work/export_preview/ ; the shared exchange folder only
           after the owner approved the list (CLAUDE.md: outbound needs the owner's approval; nothing from recon/ or tribes/).
  --list   print the list and the checks, write nothing.
Each file is checked before it is copied: a file is REFUSED when it lies under recon/, tribes/ or data/ (except the patch readmes,
which are Dynamix's published texts), or when a text line looks like quoted C/C++ source (#include, a `::` definition with a
brace, `class X :`), or names a path under recon/ or tribes/. Refused files are listed; fix or drop them, do not force them.
Writes OUTDIR/MANIFEST.csv last (file, for, bytes, sha256, what, changed), copies docs/EXCHANGE_REQUESTS.md to OUTDIR/REQUESTS.md and,
when OUTDIR is the real from_reconstruction folder, docs/EXCHANGE_README.md to the exchange folder's README.md. Check the result
with scripts/exchange_check.py.
Future uses: rerun after every session that changes a listed table; extend SETS when a new table is worth sharing.
An OUTDIR that starts with "-" (or none) prints this text and writes nothing (2026-11-22: `--help` was taken for OUTDIR and a
whole export of 70 files was written into a folder of that name in the repo root).
"""
import sys, os, re, csv, hashlib, glob, shutil, time
SETS = [  # (for, path or glob, what)
 ('both', 'tables/nightfall_v1.1_members.csv', 'A-008: the 1,005 members of the Nightfall v1.1 Clickteam installer (member, size, sha256; read with cicdec 3.0.1, owner OK 2026-11-23)'),
 ('both', 'tables/nightfall_v1.1_vol_members.tsv', 'A-008, A-009: the 10,527 members of its 160 .vol files, with sha256 and vol_sha256 (your vol_members.tsv columns)'),
 ('both', 'tables/starsiege_complete_members.csv', 'A-013: the 957 members of the Starsiege Complete Clickteam installer (member, size, sha256; cicdec 3.0.1): no GL or Glide wrapper; no program new to the four projects but Uninstall.exe'),
 ('both', 'tables/starsiege_complete_vol_members.tsv', 'A-013: the 10,405 members of its 157 .vol files, with sha256 and vol_sha256 (vol_hash.py; your vol_members.tsv columns)'),
 ('both', 'tables/sspw_mods_members.csv', 'N-037: the members of the five sspw mod installers (xj9, Shadow Army, Krystal, necromod, MODENABLER; 482 rows, crc-checked): no game exe, no mem.dll; 266 data files new to all'),
 ('both', 'outside/tools/check_clean.py', 'N-044: lists what should not leave a machine before something is published: exe/dll/obj types, binary files, hex dumps, symbolic links, disassembly-listing lines (bare, objdump, Ghidra, IDA, behind a comment mark); stdlib; 16 of 16 planted refused, 0 false hits on 1,272 C++ sources'),
 ('both', 'scripts/clickteam_im.py', 'N-037: reader for older Clickteam (Install Maker) installers that cicdec refuses; stdlib, read-only; --out NEWDIR, --csv OUT'),
 ('scripting', 'tables/cs_command_reference_retail.csv', 'your command reference joined to retail 1.000: handler addresses, name_in_1000'),
 ('scripting', 'tables/console_commands_retail.csv', 'command registrations, 1.004 and retail 1.000 addresses'),
 ('both', 'tables/console_vars_retail.csv', 'R-059: the 341 $variable names retail 1.000 holds as strings: the functions that touch each, the access (getBool, set, add = bound to a C++ variable, ...), role (switch, output, internal, family; a reading of the accesses), whether scripts, the lab or Tribes name it'),
 ('scripting', 'tables/command_handlers_retail.csv', 'command handler cases per plugin, both address sets'),
 ('scripting', 'tables/definition_fields_retail.csv', 'data-script definition fields with the storing code'),
 ('scripting', 'tables/script_fields_retail.csv', 'the fields retail registers for the nine data classes: name, type, offset (N-046)'),
 ('scripting', 'tables/definition_reads_retail.csv', 'where definition fields are read'),
 ('scripting', 'tables/datcs_columns_retail.csv', 'S-029: what each dat*.cs column is stored as in retail 1.000 (offset, kind, store address), confidence per row, arguments a command never reads (scripts/datcs_columns.py --export)'),
 ('scripting', 'tables/script_callbacks_retail.csv', 'functions that fire script callbacks'),
 ('scripting', 'tables/ted_commands_retail.csv', 'terrain editor commands'),
 ('scripting', 'tables/code_analysis_names_retail.csv', 'hand-decoded function names (guesses with confidence), both address sets'),
 ('scripting', 'docs/RECORDING_FORMAT.md', 'recording file format'), ('scripting', 'docs/SAVEGAME_FORMAT.md', 'savegame format'),
 ('scripting', 'docs/VEHICLE_CONFIG_FORMAT.md', 'vehicle file format'),
 ('scripting', 'scripts/lzh_decode.py', 'S-004: decoder for the Darkstar LZH stream of .veh/.fvh payloads (stdlib; no encoder exists here)'),
 ('both', 'scripts/decode_vehicle_config.py', 'S-004: prints the fields of .veh/.fvh files (needs lzh_decode.py beside it)'),
 ('scripting', 'scripts/lzh_encode.py', 'S-004: the LZH encoder (byte-exact on 117 of 117 vehicle files)'),
 ('scripting', 'scripts/build_vehicle_config.py', 'S-004: builds .veh/.fvh from a JSON spec, dumps existing ones to it (needs lzh_encode.py, lzh_decode.py)'), ('scripting', 'docs/AI_BAYES_NETS.md', 'AI networks'),
 ('lab', 'scripts/mis_tool.py', 'L-007: dump, build and check .mis mission files (75 of 75 retail files byte for byte; fields of place, vehicle, interior, SimTrigger (L-016); needs tables/persist_classes_retail.csv)'),
 ('lab', 'tables/persist_classes_retail.csv', 'L-007: persistent classes of retail 1.000 by tag or id, with their read functions (mis_tool.py reads it)'),
 ('lab', 'docs/MIS_FORMAT.md', 'L-007: the .mis container layout, the decoded classes (StaticInterior, SimTrigger: L-016) and what is not decoded yet'),
 ('lab', 'scripts/lzh_decode.py', 'L-007: decoder for the LZH stream inside Herc, Tank and Flyer data'),
 ('lab', 'scripts/lzh_encode.py', 'L-007: the LZH encoder; mis_tool.py re-encodes an edited vehicle with it'),
 ('both', 'scripts/ted_tool.py', 'N-013: terrain reader for all (made for the lab, L-014): .ted.vol members, GridFile .dtf, GridBlock .dtb; needs vol_hash.py and lzh_decode.py beside it'),
 ('both', 'scripts/vol_hash.py', 'N-013: Darkstar volume members and their sha256 (ted_tool.py reads volumes with it)'),
 ('both', 'scripts/lzh_decode.py', 'N-013: decoder for the Darkstar LZH stream (ted_tool.py, decode_vehicle_config.py need it beside them)'),
 ('both', 'scripts/extract_vol.py', 'N-050: Darkstar .vol extractor: names truncated volumes (--salvage writes the whole blocks), no longer overwrites members of one base name (new _index.csv column file); needs lzh_decode.py beside it'),
 ('lab', 'scripts/ted_tool.py', 'L-014: dump and check terrain: .ted.vol members, GridFile .dtf, GridBlock .dtb (heights, materials, light map); heights CSV of the whole terrain (157 of 157 held volumes parse to the last byte; needs lzh_decode.py, vol_hash.py)'),
 ('lab', 'scripts/vol_hash.py', 'L-014: Darkstar volume members (ted_tool.py reads volumes with it); also the member sha256 index'),
 ('lab', 'scripts/parse_recording2.py', 'R-033: walks a .rec to its end (55 of 56 distinct Starsiege recordings; kinds, frames, packets)'),
 ('both', 'docs/FRAME_PROFILE_R060.md', 'N-032, R-060 (6): the lab\'s CPU trace of the retail 1.000 client mapped to retail functions: where a frame goes (AMD OpenGL driver threads, two draws per terrain square, why multitexture is off)'),
 ('both', 'scripts/gl_exports_check.py', 'N-033, R-062/R-063: does an opengl32.dll export every name retail 1.000 asks for (reads the DLL, runs nothing; needs gl_required_exports.csv beside it or under ../tables)'),
 ('both', 'tables/gl_required_exports.csv', 'N-033: the 360 opengl32 and 2 glu32 export names the retail 1.000 OpenGL loader requires, in slot order'),
 ('lab', 'scripts/ssnet.py', 'R-033: decodes the events of each recorded packet (needs ssbits.py and a 1.004 exe for the text Huffman table)'),
 ('lab', 'scripts/ssbits.py', 'R-033: the bit reader ssnet.py uses'),
 ('scripting', 'scripts/parse_recording2.py', 'the recording walker, current version (yours is older: held_twice 2026-11-23); Starsiege-only, retail 1.000'),
 ('scripting', 'scripts/ssnet.py', 'the recorded-packet event decoder, current version (tables from the 1.000 exe)'),
 ('scripting', 'scripts/ssbits.py', 'the bit reader ssnet.py uses'),
 ('scripting', 'docs/AI_ORDERS.md', 'how order() reaches a vehicle (1.004 addresses)'),
 ('scripting', 'docs/SCRIPT_FACTS_FROM_RECON.md', 'script-visible behaviour read while rebuilding files byte for byte (retail 1.000): saves, $mission:: variables, pilot experience, order masks, key mapping, HUD timers'),
 ('lab', 'docs/SCRIPT_FACTS_FROM_RECON.md', 'L-017 (sec. 20, messageBox 255+) and the other script-visible behaviour read in retail 1.000, the copy the scripting project gets'),
 ('both', 'docs/RELEASE_BUILDS.md', 'N-015: every Starsiege, Tribes and Dynamix build we know of, with what each shows (release ladder, pre-releases, tools, ES2-era exes); scripting held a copy older than 2026-11-22'),
 ('both', 'docs/COLLABORATION.md', 'the operating manual for working together: places, protocol, tools, skills, rules, traps'),
 ('both', 'docs/THREE_PROJECTS.md', 'the three plans compared, who owns what, how to exchange'),
 ('both', 'docs/EXCHANGE_NOTES.md', 'notes for the other projects, one dated section each: N-017 R-059 optional part taken in, console_vars_retail.csv regenerated (lab); N-013 tool changes of 2026-11-25 (exchange_check.py 6x quicker, ted_tool.py for all); N-012 tool work of 2026-11-25 (session and agent token cost, session_review.py); N-001 the community Go tool vol packs volumes the game would misread (scripting, lab); N-002 the history of the community exes 1.003r and 1.004r (archive); N-003 38 tools and 8 notes the scripting project holds are copies of ours, and which copy is kept current (scripting)'),
 ('both', 'docs/TOOL_INDEX.md', 'catalogue: one line for every tool the reconstruction holds (exe readers, readers and writers of game files, checks); most are not in this export: ask for one with a request instead of writing a second (owner agreed 2026-11-22; --find reads this file)'),
 ('archive', 'docs/AGENT_PLAN_ARCHIVE.md', 'superseded record of a proposal to the archive project (not instructions; owner 2026-11-19: three peers, no coordinator)'),
 ('scripting', 'docs/AGENT_PLAN_SCRIPTING.md', 'superseded record of a proposal to the scripting project (not instructions; owner 2026-11-19: three peers, no coordinator)'),
 ('both', 'scripts/exchange_manifest.py', 'writes your MANIFEST.csv from a small DROP.csv, in one step, then runs the check'),
 ('both', 'scripts/session_review.py', 'where a Claude Code session spent its tokens, from its transcript: totals, tool results by kind, agents (since 2026-11-27 workflow agents too, N-028); --project DIR for your own project (N-012, L-013)'),
 ('both', 'scripts/request_status.py', 'N-047: our rows not done that the addressee already answered (--behind), and a row set to a status with a line (reads the six-cell form of our request table only)'),
 ('both', 'scripts/probes/exchange_check_race.py', 'N-048: the gate of exchange_check.py WAIT case (a publish caught half way is not an ERROR, damage is): a scratch exchange folder in seven states, 9 of 9'),
 ('both', 'scripts/swarm_cost.py', 'N-028: per agent of a workflow run tokens, requests, cache read, cost units, tool uses, minutes (needs session_review.py beside it; the join with swapped bytes is ours)'),
 ('both', 'scripts/probes/listing_scan.py', 'N-085: tracked files of a git repository that hold a listing of retail code (address + mnemonic lines); run before a public push'),
 ('both', 'scripts/safe_copy.py', 'copy a file or folder: never overwrites or deletes, every copy read back from the disk'),
 ('both', 'scripts/index_verify.py', 'reads every file of a hash list twice from the disk: wrong entries, changed files, unstable reads'),
 ('both', 'scripts/retail_lookup.py', 'look a command, function, class or address up in the exported tables'),
 ('both', 'scripts/verify_extracted.py', 'after unpacking a zip/7z/rar: every unpacked file, read from disk, against the CRC in the archive'),
 ('both', 'scripts/archive_test.py', 'tests every archive of a hash index with its own checksums: files that arrived cut short or damaged'),
 ('both', 'scripts/kit_check.py', 'does this machine and your project folder have what you need: run it once after the move'),
 ('both', 'tools/agent_kit/skills/starsiege-exchange/SKILL.md', 'skill: copy its folder into your .claude/skills/'),
 ('both', '.claude/skills/verified-copy/SKILL.md', 'skill: copy its folder into your .claude/skills/'),
 ('both', 'scripts/exchange_check.py', 'checks the exchange folder and shows what is new for you; run it at the start of every session (N-048: WAIT = a publish caught half way, exit code 2; problem lines kept in problems_<me>.log; N-054: a differing file is read twice more, a bad cache row is a NOTE)'),
 ('archive', 'tables/recordings_people.csv', 'A-005: handles, squad fields, chat and game text from 23 Starsiege recordings (file, sha256, frame, packet offset; readable=n marks a misdecoded text); made by scripts/rec_people.py'),
 ('archive', 'scripts/rec_people.py', 'A-005: the tool that made recordings_people.csv (needs ssnet.py, ssbits.py, parse_recording2.py of ours and a 1.004 exe; ask for them if you want to run it)'),
 ('archive', 'tables/holdings.csv', 'every archive, image, build and patch file the reconstruction holds: name, size, sha256'),
 ('both', 'tables/patch_notes.csv', 'the official patch notes 1.002-1.004, one row per note, with the functions they touch'),
 ('both', 'data/patches/readmes/**/*', 'the three official patch readmes, extracted byte-exact from the patch installers'),
 ('archive', 'tables/evidence_builds.csv', 'identification of every exe/dll held: sha256, protocol string, compiler banner, build date strings, classes'),
 ('archive', 'tables/evidence_inbox.csv', 'the same for the files picked from your collection'),
 ('archive', 'tables/build_provenance.csv', 'which of your manifest entries are builds identified here'),
 ('archive', 'scripts/rtpatch.py', 'reads RTPatch installers without running them'), ('archive', 'scripts/iscab.py', 'reads InstallShield 5 and 6 cabinets (A-010: v6, MD5 checked, loose-file entries skipped; A-011: header-only cabinets counted, not run off the end; 2026-11-26: version 0x01000004 cabinets with data read as one deflate stream per file)'),
 ('archive', 'scripts/iso_bin.py', 'lists and extracts raw CD images (A-010: 512-byte logical blocks; A-011: UCS-2 names in the primary tree)'),
 ('archive', 'scripts/szdd.py', 'A-010: expands Microsoft SZDD .DL_/.EX_ files'), ('archive', 'scripts/vol_hash.py', 'A-009: member and volume sha256 of every Darkstar volume under a folder'), ('archive', 'scripts/pe_debugdir.py', 'debug directory of a PE file'),
 ('archive', 'scripts/wise_scan.py', 'A-012: read-only Wise installer scanner (members CRC-checked, named from the script)'), ('archive', 'tables/wise_tribes_fullgame.csv', 'A-012: the 1786 members of tribes_fullgame.exe with sha256 and install path'),
 ('both', 'scripts/contact_scan.py', 'counts phone-like and address-like lines before a publication; prints no text'),
 ('archive', 'scripts/inbox_index.py', 'hash index of a tree'), ('archive', 'scripts/inbox_nested.py', 'members of nested archives without unpacking'),
 ('archive', 'docs/NAMES_WANTED.md', 'R-050, the missing names (the owner: your primary goal; he confirms it himself): what is wanted with exact file names, ranked leads, how to check a find'),
 ('archive', 'docs/names_export/classes.html', 'owner 2026-11-25: every class of retail 1.000 from its own RTTI, the same plain form (Class name, Size in hex)'),
 ('archive', 'docs/names_export/functions.html', 'owner 2026-11-25 (to keep and show): every retail 1.000 function with its name, in the form of the IDA function list (Function name, Start, Length in hex; sub_XXXXXX when unnamed); Tribes-derived names included (owner OK); made by scripts/names_export.py; where each name comes from: tables/names_export_retail.csv'),
 ('archive', 'tables/names_export_retail.csv', 'the same function rows as CSV: addr, size, name, source, confidence, state'),
 ('archive', 'tables/names_export_classes_retail.csv', 'the class rows: RTTI name, size, bases, named functions, rebuilt, bytes'),
 ('archive', 'tables/names_missing_classes.csv', 'R-050: every retail 1.000 class, where its member names can come from today, how much of its code is unstarted; 314 classes have no source'),
 ('archive', 'scripts/debug_scan.py', 'R-050: finds files that carry names: PDB, TDS, objects, libraries, exes with debug information, unstripped ELF, linker maps, developer leftovers, Dynamix build names, developer path strings'),
 ('archive', 'scripts/june_names_retail.py', 'N-025: places June 1999 debug-build names on unnamed retail 1.000 functions by object order (gate in its docstring); needs msvc1999.py beside it'),
 ('archive', 'scripts/msvc1999.py', 'N-025: reader of the June 1999 MSVC debug build (COFF objects, .debug$S, PDB 2.00) used by june_names_retail.py'),
 ('archive', 'tables/msvc1999_names_retail.csv', 'N-025: the 17 June 1999 names placed on retail 1.000 functions, with evidence and confidence'),
 ('archive', 'scripts/probes/msvc1999_check.py', 'R-050: reads COFF objects and PDB 2.00 type streams (class layouts, names); run it on a candidate find'),
 ('lab', 'scripts/probes/shape_anim_scan.py', 'R-046 FxStatic (N-016): lists StaticShapes whose animation slot in use has duration 0.0, the retail 1.000 load crash 0xC000008E; needs mis_tool.py beside it'),
 ('archive', 'scripts/probes/shape_anim_scan.py', 'N-016: lists the StaticShapes of a community .mis that end retail 1.000 at load (an animation duration of 0.0); needs mis_tool.py beside it'),
 ('archive', 'scripts/mis_tool.py', 'N-016: the .mis reader and builder (dump, build, check; 75 of 75 retail files byte for byte); shape_anim_scan.py reads with it'),
 ('archive', 'tables/persist_classes_retail.csv', 'N-016: persistent classes of retail 1.000 by tag or id (mis_tool.py reads it)'),
 ('both', 'tables/siege_extender_addresses_check.csv', 'N-052: the Siege Extender config.json (matthew-rindel) held against retail 1.000: 21 of 21 agree; its 1.004 GetGameRoot is a getClass'),
 ('archive', 'scripts/lzh_encode.py', 'N-016: the LZH encoder mis_tool.py imports'),
 ('archive', 'scripts/lzh_decode.py', 'N-016: the LZH decoder mis_tool.py imports (the same file as both/scripts/)'),
 ('archive', 'scripts/msvc1999_ghidra_types.py', 'N-069: June 1999 PDB classes of retail size as Ghidra types (needs probes/msvc1999_check.py)'),
 ('archive', 'scripts/SSApplyTypes.java', 'N-069: Ghidra headless script that applies those types and types this on named functions'),
 ('both', 'scripts/find_file.py', 'N-016: find a file by name in all four projects, the inbox, the exchange and the backup (read only; prints every root it searched)'),
]
# Unpacked installer contents for the archive (owner 2026-11-28: "And the archive will need the contents please"). Only folders under
# data/inbox_extract/ that WE unpacked from the archive's own installers (no recon/, no tribes/, no Dynamix source); copied to
# <who>/unpacked/<name>/ with the member paths kept. A file whose copy already has the same size and mtime is not copied again; every
# new copy is read back from disk and its sha256 compared (this PC flips bits, CLAUDE.md), a mismatch stops the export.
CONTENTS = [  # (for, source folder, published name, what)
 ('archive', 'data/inbox_extract/starsiege_complete', 'starsiege_complete', 'A-013: Snow\'s Starsiege Complete (archive.org starsiege-complete), all 957 members as cicdec 3.0.1 unpacked them; list: tables/starsiege_complete_members.csv'),
 ('archive', 'data/inbox_extract/sspw_mods', 'sspw_mods', 'N-037: the five sspw mod installers (one folder each, xj9_inner = the installer inside xj9.exe); list: tables/sspw_mods_members.csv'),
 ('archive', 'data/inbox_extract/nightfall_v1.1', 'nightfall_v1.1', 'A-008: the Nightfall v1.1 installer, all 1,005 members as cicdec 3.0.1 unpacked them; list: tables/nightfall_v1.1_members.csv'),
]
def copy_contents(out, rows, dry):
    n_new = 0
    for who, src, name, what in CONTENTS:
        if not src.startswith('data/inbox_extract/') or not os.path.isdir(src):
            sys.exit('REFUSED contents %s: not an unpacked folder under data/inbox_extract/' % src)
        for d, _, fs in os.walk(src):
            for f in sorted(fs):
                p = os.path.join(d, f); rel = os.path.relpath(p, src).replace(os.sep, '/')
                g = 'unpacked/%s/%s' % (name, rel); b = open(p, 'rb').read(); h = hashlib.sha256(b).hexdigest()
                rows.append((g, who, len(b), h, what, time.strftime('%Y-%m-%d', time.gmtime(os.path.getmtime(p)))))
                if dry or not out: continue
                q = os.path.join(out, who, g)
                st = os.stat(p)
                if os.path.exists(q) and os.path.getsize(q) == st.st_size and int(os.path.getmtime(q)) == int(st.st_mtime): continue
                os.makedirs(os.path.dirname(q), exist_ok=True); shutil.copy2(p, q); n_new += 1
                if hashlib.sha256(open(q, 'rb').read()).hexdigest() != h:
                    sys.exit('COPY DAMAGED: %s reads back with another sha256; nothing published (MANIFEST not rewritten)' % q)
    if n_new: print('contents: %d files copied and read back, sha256 equal' % n_new)

SRC = re.compile(r'^\s*#\s*include\s*[<"]|^\s*(class|struct)\s+\w+\s*:\s*(public|private)|\w+::\w+\s*\([^)]*\)\s*(const\s*)?\{|\b(recon|tribes)/[\w/]+\.(cpp|h|asm)\b', re.I)
def check(p):
    if p.startswith(('recon/', 'tribes/')) or (p.startswith('data/') and not p.startswith('data/patches/readmes/')): return 'under a private folder'
    if p.endswith(('.py',)) or p.startswith('data/patches/readmes/'): return ''
    try: txt = open(p, encoding='utf-8', errors='replace').read()
    except OSError as e: return 'unreadable: %s' % e
    hits = [i + 1 for i, l in enumerate(txt.split('\n')) if SRC.search(l)]
    return ('source-like or private-path lines: %s' % hits[:8]) if hits else ''
def main():
    a = [x for x in sys.argv[1:] if x != '--list']; dry = '--list' in sys.argv
    if not a or any(x.startswith('-') for x in a): sys.exit(__doc__)      # no OUTDIR, -h, --help or a mistyped option: usage, write nothing
    out = a[0] if a else None; rows = []; refused = []
    if out and not dry:      # never write into a folder that is not ours (the other projects' MANIFEST.csv and REQUESTS.md would be overwritten)
        o = os.path.abspath(out); b = os.path.basename(o); par = os.path.dirname(o)
        sib = os.path.isdir(par) and any(x.startswith('from_') for x in os.listdir(par))
        if (b.startswith('from_') and b != 'from_reconstruction') or (sib and b != 'from_reconstruction') or any(x.startswith('from_') for x in (os.listdir(o) if os.path.isdir(o) else [])):
            sys.exit('REFUSED: %s is not this project\'s exchange folder (only .../from_reconstruction, or a preview folder outside the exchange folder)' % out)
    for who, pat, what in SETS:
        files = [f for f in sorted(glob.glob(pat, recursive=True)) if os.path.isfile(f)]
        if not files: refused.append((pat, 'missing')); continue
        for f in files:
            why = check(f)
            if why: refused.append((f, why)); continue
            g = f.replace('tools/agent_kit/', '').replace('.claude/skills/', 'skills/')     # skills are exported as skills/<name>/SKILL.md
            b = open(f, 'rb').read(); rows.append((g, who, len(b), hashlib.sha256(b).hexdigest(), what, time.strftime('%Y-%m-%d', time.gmtime(os.path.getmtime(f)))))
            if not dry and out:
                d = os.path.join(out, who, os.path.dirname(g)); os.makedirs(d, exist_ok=True); shutil.copy2(f, d)
    copy_contents(out, rows, dry)
    low = {}
    for r in rows:
        k = r[0].lower()
        if k in low and low[k] != r[0]: sys.exit('REFUSED: %s and %s differ only in case; on the Windows drive they would be one file' % (low[k], r[0]))
        if '/' not in k and k in ('manifest.csv', 'requests.md', 'seen.csv', 'drop.csv', 'readme.md'): sys.exit('REFUSED: %s has the name of a protocol file' % r[0])
        low[k] = r[0]
    if not dry and out:
        for d, ds, fs in os.walk(out):              # 2026-11-23: bytecode left by a tool that was run in place is not part of the drop
            if os.path.basename(d) == '__pycache__': shutil.rmtree(d)
        if os.path.exists('docs/EXCHANGE_REQUESTS.md'): shutil.copy2('docs/EXCHANGE_REQUESTS.md', os.path.join(out, 'REQUESTS.md'))
        if os.path.basename(out.rstrip('/')) == 'from_reconstruction' and os.path.exists('docs/EXCHANGE_README.md'):
            shutil.copy2('docs/EXCHANGE_README.md', os.path.join(os.path.dirname(out.rstrip('/')), 'README.md'))   # the folder's rules, kept in this repo
        with open(os.path.join(out, 'MANIFEST.csv.tmp'), 'w', newline='') as fh:   # written last and in one step: a reader never sees half a drop as valid
            w = csv.writer(fh, lineterminator='\n'); w.writerow(['file', 'for', 'bytes', 'sha256', 'what', 'changed']); w.writerows(rows)
        os.replace(os.path.join(out, 'MANIFEST.csv.tmp'), os.path.join(out, 'MANIFEST.csv'))
    print('%d files, %d B %s; refused %d' % (len(rows), sum(r[2] for r in rows), 'listed' if dry or not out else 'written to ' + out, len(refused)))
    for f, why in refused: print('  REFUSED %s: %s' % (f, why))
main()
