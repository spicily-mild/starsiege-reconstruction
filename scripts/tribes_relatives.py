#!/usr/bin/env python3
"""Tribes relatives of a retail range: which Tribes source files hold the run's class name or its strings (2026-11-23).
Why: SimGui::SmackerCtrl was queued as Starsiege-only although Tribes has FearGui::SmackerCtrl (program/code/fearGuiSmacker.cpp,
same smackW32.dll / _SmackOpen@12 strings); the brief only looked for the BASES in Tribes. Owner, 2026-11-23: "Make sure you're
using Tribes source files to inform your decisions before starting work on recovery". make_brief.py prints this as a section.
usage (repo root): python3 -I scripts/tribes_relatives.py CLASS|- 0xLO 0xHI [--top N]
  CLASS  the class name (namespace stripped; a Tribes .cpp that DEFINES `Name::f(`); `-` for none
  The range's strings come from blockmap.py (string column); each is searched as fixed text in tribes/ .cpp/.h/.cs/.strings.
Prints: class-name hits (files), then files ranked by the number of the range's distinct strings they hold, with examples.
A hit is a lead to read, not a file match: a shared string (a pref name, a GUI tag) can sit in several files.
Gate: scripts/probes/tribes_relatives_gate.py (retail ranges of swapped Tribes back-ports, the true file known): score in the
docstring of that probe and here. SCORE (2026-11-23, round 1, strings only, no class name): of 128 swapped back-ports, 99 with usable strings: the true Tribes file
first 89 (90%), top 3 94 (95%), found 99 (100%); 29 ranges have no usable string (the class-name search is all there is then). Passed.
Round 2 (same day): the class-name line now needs a DEFINITION (`Name::f(` in a Tribes .cpp), not any use of the word. That line has
no gate of its own (no independent truth): a lead only. Limits measured by scripts/probes/tribes_sibling_sweep.py: string evidence sees
45% of known pairs at >= 3 rare strings (release builds drop assert texts) and 44% of files have under 3 rare strings: a clean result
here does NOT prove a class has no Tribes relative. The Tribes game headers (program/inc) are missing from the tree; since 2026-11-23 the
class-name part also prints the class of that name in a third party's RE-CREATED game headers (scripts/fork_names.py: names informed,
layout guessed; same gate status as the class-name line: a lead only)."""
import os, re, subprocess, sys, tempfile, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXT = ['--include=*.cpp', '--include=*.h', '--include=*.cs', '--include=*.CPP', '--include=*.H', '--include=*.strings']

def range_strings(lo, hi):
    p = subprocess.run([ROOT + '/.venv/bin/python', '-I', 'scripts/blockmap.py', hex(lo), hex(hi)], cwd=ROOT,
                       capture_output=True, text=True, errors='replace')
    out = set()
    for line in p.stdout.splitlines():
        parts = line.split('|')
        if len(parts) < 3: continue
        for s in parts[1].split(' ; '):
            s = s.strip().rstrip('*').strip()
            if len(s) >= 5 and '\\' not in s and re.search(r'[A-Za-z]{3}', s): out.add(s)
    return sorted(out)

_FILES = None
def name_core(s):
    """A class or file name without the GUI prefixes, lower case, Control = Ctrl (GuiIRCBanControl, fearGuiIRCBanControl -> ircbanctrl)."""
    s = re.sub(r'\.(cpp|c)$', '', s.split('::')[-1].lower())
    for p in ('feargui', 'simgui', 'fear', 'gui'):
        if s.startswith(p) and len(s) - len(p) >= 4: s = s[len(p):]; break
    if s.startswith('irc') and len(s) >= 7: s = s[3:]      # W-062 (2026-12-01): GuiActiveTextEdit lives in fearGuiIRCActiveTextEdit.cpp
    return s.replace('control', 'ctrl')

def same_name_files(cls):
    """Tribes .cpp files whose name is the class's name, GUI prefixes aside (2026-11-27: SimGui::GuiShapeView was run as a Starsiege-only
    class while tribes/program/code/fearGuiShapeView.cpp exists; its Tribes class is FearGui::ShapeView, so the definition search found
    nothing and the range's three strings are in no Tribes file). A lead: the same name is not the same code.
    Score (scripts/probes/same_name_gate.py, 2026-11-27, one round; truth = 213 classes with 3+ named functions in a swapped Tribes-named
    file): the name finds the true file for 88 (41%), another file for 1; nothing for 124 (classes named unlike their file). So a hit is
    right 88 times of 89, and no hit says nothing.
    W-062 (2026-12-01, the round's second change): an 'irc' prefix is dropped too (GuiActiveTextEdit -> fearGuiIRCActiveTextEdit.cpp);
    gate after it: 214 classes, true file 89, another file 1, nothing 124 (the same as before it)."""
    global _FILES
    if _FILES is None:
        _FILES = collections.defaultdict(list)
        for d, _, fs in os.walk(os.path.join(ROOT, 'tribes')):
            for f in fs:
                if f.lower().endswith(('.cpp', '.c')): _FILES[name_core(f)].append(os.path.relpath(os.path.join(d, f), ROOT))
    parts = cls.split('::')
    if len(parts) >= 2 and parts[-2] not in ('SimGui', 'FearGui', 'Persistent'):      # a nested class lives in its outer class's file:
        cs = [name_core(parts[-2]), name_core(''.join(parts[-2:]))]                   # InputConfig::Plugin -> inputconfig, not every *Plugin file
    else: cs = [name_core(cls)]
    return sorted({f for c in cs if len(c) >= 4 for f in _FILES.get(c, [])})

def relatives(cls, lo, hi, top=5):
    o = []
    if cls and cls != '-':
        sn = same_name_files(cls)
        o.append('Tribes file of the same name (prefixes Fear/Sim/Gui aside; a lead, read it): %s' % (', '.join(sn) if sn else 'none'))
    if cls and cls != '-':
        short = cls.split('::')[-1]
        # round 2 (2026-11-23): a DEFINITION `Short::` in a .cpp, not any use of the word (SimEvent, Persistent::Base were noise)
        p = subprocess.run(['grep', '-rlE', r'(^|[^A-Za-z0-9_])%s::~?[A-Za-z_]+\s*\(' % re.escape(short), 'tribes', '--include=*.cpp', '--include=*.CPP'],
                           cwd=ROOT, capture_output=True, text=True, errors='replace')
        files = sorted(set(p.stdout.split()))
        o.append('class `%s` defined (`%s::f(`) in: %s' % (short, short, ', '.join(files[:8]) + (' (+%d)' % (len(files) - 8) if len(files) > 8 else '') if files else 'not in tribes/'))
        try:      # 2026-11-23 (owner: the fork headers' class names are highly informed): the re-created Tribes game headers, by class name
            sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
            import fork_names
            o.extend(fork_names.lines_for(cls))
        except Exception as e:
            o.append('fork headers: not read (%s)' % e)
    strs = range_strings(lo, hi)
    if not strs:
        o.append('strings of the range: none usable'); return o, []
    with tempfile.NamedTemporaryFile('w', delete=False, suffix='.pat') as f:
        f.write('\n'.join(strs) + '\n'); pat = f.name
    p = subprocess.run(['grep', '-rFo', '-f', pat, 'tribes'] + EXT, cwd=ROOT, capture_output=True, text=True, errors='replace')
    os.unlink(pat)
    hits = collections.defaultdict(set)
    sset = set(strs)
    for line in p.stdout.splitlines():
        fn, _, m = line.partition(':')
        if m in sset: hits[fn].add(m)
    rank = sorted(hits.items(), key=lambda kv: (-len(kv[1]), kv[0]))
    o.append('strings of the range: %d; Tribes files holding them (distinct strings, examples):' % len(strs))
    for fn, ss in rank[:top]:
        o.append('  %3d  %s  %s' % (len(ss), fn, ' ; '.join(sorted(ss, key=len, reverse=True)[:4])[:150]))
    if not rank: o.append('  none')
    return o, rank

if __name__ == '__main__':
    a = sys.argv[1:]
    top = 5
    if '--top' in a: i = a.index('--top'); top = int(a[i + 1]); del a[i:i + 2]
    if len(a) != 3: sys.exit(__doc__)
    lines, _ = relatives(a[0], int(a[1], 16), int(a[2], 16), top)
    print('\n'.join(lines))
