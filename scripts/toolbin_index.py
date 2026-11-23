#!/usr/bin/env python3
"""Index of the engine source files inside the Dynamix tool binaries (debug builds: reference only, never matched or run).
Named tool_index.py until 2026-11-23: it was run by mistake for script_index.py (which writes docs/TOOL_INDEX.md) and rewrote
tables/tool_index.csv with other inputs. The table keeps its name.

usage (repo root): .venv/bin/python -I scripts/toolbin_index.py [--match] [--tools SUBSTR,...] [--files NAME,...]
  Step 1 (always): every tool binary of tables/evidence_builds.csv with at least 5 source-path strings (exe/dll under 1 MB,
  not the C runtime) is scanned for `__FILE__` strings (`code\\filrstrm.cpp`, ...: a debug build keeps one per file that
  asserts). Each name is looked up in the Tribes tree (library, path). Writes tables/tool_index.csv: file, library, in_tribes,
  recon (a recon copy exists), swapped (in the relink), then one column per tool (`s` = its path string is in the tool).
  Step 2 (--match): each indexed .cpp that compiles is built with the tools' flags (tool_compare.DEBUG_FLAGS; the recon copy if
  there is one, else the Tribes file) into work/dbgidx, and its functions are searched in each tool (as tool_compare.py: fixup
  bytes wildcarded, at least 16 fixed bytes). The tool's column becomes `s found/total`. A high count means the tool holds
  the same 1999 code as our file; a low one with the string present means the tool's copy differs (older or newer source).
  Prints a summary per tool and the files that are not in the relink yet but are in a tool (where a tool can help)."""
import csv, glob, os, re, sys, concurrent.futures
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
argv = sys.argv[1:]
def opt(k):
    if k in argv: i = argv.index(k); v = argv[i + 1]; del argv[i:i + 2]; return v
only_tools = (opt('--tools') or '').lower().split(',') if '--tools' in sys.argv else None
only_files = (opt('--files') or '').lower().split(',') if '--files' in sys.argv else None
match = '--match' in argv

def num(x):
    try: return int(x)
    except ValueError: return 0
tools = []
for r in csv.DictReader(open(ROOT + '/tables/evidence_builds.csv')):
    p = ROOT + '/' + r['path']; b = os.path.basename(p)
    if r['kind'] in ('exe', 'dll') and num(r['src']) >= 5 and num(r['size']) < 1_000_000 and not b.upper().startswith('MSVC') \
       and not re.match(r's\d+to|patchw', b) and os.path.exists(p):
        if only_tools and not any(t in b.lower() for t in only_tools): continue
        tools.append(p)
labels = []
for p in tools:                                           # short unique labels
    b = os.path.basename(p); lab = b if b not in labels else b + '@' + p.split('/')[-3][:12]
    labels.append(lab)

tribes = {}
for p in glob.glob(ROOT + '/tribes/**/*.*', recursive=True):
    if p.lower().endswith(('.cpp', '.h', '.c', '.asm', '.inl')): tribes.setdefault(os.path.basename(p).lower(), p)
recon = {os.path.basename(p).lower(): p for p in glob.glob(ROOT + '/recon/*/code/*.cpp')}
swapped = {m.group(1).lower() for l in open(ROOT + '/tools/swaps.txt') if not l.lstrip().startswith('#')
           for m in [re.search(r'recon/\S+/(\w+\.(?:cpp|asm))', l)] if m}

PAT = re.compile(rb'([A-Za-z0-9_\\/.:~ -]{0,80}?)([A-Za-z0-9_~]+\.(?:cpp|c|h|asm|inl))\x00', re.I)
has = {}                                                  # file -> {label: path string}
for p, lab in zip(tools, labels):
    d = open(p, 'rb').read()
    for m in PAT.finditer(d):
        f = m.group(2).decode('latin-1').lower()
        if only_files and f.rsplit('.', 1)[0] not in only_files: continue
        has.setdefault(f, {}).setdefault(lab, (m.group(1) + m.group(2)).decode('latin-1'))

found = {}
if match:
    import tool_compare as tc, calibrate as c
    out = ROOT + '/work/dbgidx'; os.makedirs(out, exist_ok=True)
    def build(f):
        src = recon.get(f) or tribes.get(f)
        if not src or not f.endswith('.cpp'): return f, None
        try: return f, c.compile_at(src, out, (c.BASE + ' ' + tc.DEBUG_FLAGS).strip())
        except Exception as e: return f, None
    with concurrent.futures.ThreadPoolExecutor(4) as ex: objs = dict(ex.map(build, sorted(has)))
    blobs = {lab: tc.first_section(p)[0] for p, lab in zip(tools, labels)}
    for f, obj in objs.items():
        if not obj: continue
        fs = [(n, b, m) for n, b, m in tc.functions(obj) if len(b) - len(m) >= 16]
        for lab in has[f]:
            hit = 0
            for n, b, m in fs:
                pat = b''.join(b'.' if i in m else re.escape(b[i:i + 1]) for i in range(len(b)))
                hit += bool(re.search(pat, blobs[lab], re.S))
            found[(f, lab)] = (hit, len(fs))

with open(ROOT + '/tables/tool_index.csv', 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n'); w.writerow(['file', 'library', 'in_tribes', 'recon', 'swapped'] + labels)
    for f in sorted(has):
        tp = tribes.get(f); lib = tp.split('/darkstar/')[1].split('/')[0] if tp and '/darkstar/' in tp else (tp.split('/tribes/')[1].split('/')[0] if tp else '')
        w.writerow([f, lib, 'y' if tp else '', 'y' if f in recon else '', 'y' if f in swapped else ''] +
                   [('s' + (' %d/%d' % found[(f, lab)] if (f, lab) in found else '')) if lab in has[f] else '' for lab in labels])
print('%d tool binaries, %d distinct source files named in them (%d are Tribes files, %d have a recon copy, %d are in the relink)' %
      (len(tools), len(has), sum(f in tribes for f in has), sum(f in recon for f in has), sum(f in swapped for f in has)))
print('%-34s %5s %7s %7s%s' % ('tool', 'files', 'tribes', 'cpp', '   functions found/searched (--match)' if match else ''))
for p, lab in zip(tools, labels):
    fs = [f for f in has if lab in has[f]]
    hit = sum(found[(f, lab)][0] for f in fs if (f, lab) in found); tot = sum(found[(f, lab)][1] for f in fs if (f, lab) in found)
    print('%-34s %5d %7d %7d%s' % (lab[:34], len(fs), sum(f in tribes for f in fs), sum(f.endswith('.cpp') for f in fs), '   %d/%d' % (hit, tot) if match else ''))
todo = sorted(f for f in has if f.endswith('.cpp') and f in tribes and f not in swapped)
print('engine .cpp files in a tool but not in the relink (%d): %s' % (len(todo), ' '.join(f[:-4] for f in todo)))
