#!/usr/bin/env python3
"""Files of this project that another Starsiege project also holds under the same name: which copies still equal ours.
usage (repo root): python3 -I scripts/held_twice.py [--same] [--kind docs|scripts|skills]
  default: one summary line per project and kind, then every copy that DIFFERS (name, their path, sizes, which is newer);
  --same also lists the copies that are byte for byte ours.
What is compared: our docs/*.md, scripts/**/*.py and the skills (.claude/skills/**/SKILL.md and the exported ones under
tools/agent_kit/skills/), by file name, against every file of that name under the other projects' docs/, scripts/ and
.claude/skills/ (read in place, read-only; nothing is written anywhere). A DIFFERS line for an exported skill means that
project has not yet taken the new copy from the exchange.
Why (2026-11-22, the owner: "tighten up our goals so work isnt doubling up via the exchange"): the scripting project grew out of
the same first project as this one, so 38 of our tools and 7 of our notes sit there as copies; the lab keeps the exported tools in
its own folder. A fix made in one copy does not reach the other, and a reader cannot tell which one is current. The rule
(docs/PRESERVATION_PLAN.md section 0): what the exe contains and the game's file formats are this project's subject, so our copy
is the master and the others ask for a change; COMMUNITY_DOCS_CHECK.md is the other way round. This tool only shows the state.
Run it at a handoff after changing a tool or note that is held twice (skill handoff, step 6a), and before telling another
project that its copy is stale.
Gate (owner's rule for tools), measured 2026-11-22 against two counts made by hand the same day, two rounds. The seven notes
that PRESERVATION_PLAN section 0 listed as equal in the scripting project: 7 of 7 SAME, plus an eighth that list had missed
(PATCH_SCRIPT_CHANGES.md); COMMUNITY_DOCS_CHECK.md DIFFERS with theirs newer, as written there. Scripts: 38 SAME and 2 DIFFERS
in the scripting project, 4 SAME in the lab (its scripts/from_reconstruction/), 0 in the archive: the same as a separate count
over all their .py files. Round 1 printed 5 DIFFERS lines, read by hand: 3 real (COMMUNITY_DOCS_CHECK.md: theirs is the current
one; RELEASE_BUILDS.md and func_summary.py: theirs are our files as they stood on 2026-11-16), 2 false (HANDOFF.md and
session_start.py: every project has its own file of that name). Round 2 skips such names (OWN): 3 lines, all real.
Future uses: a line in session_start.py if copies start to drift; the same check for tables once a project keeps ours in its tree.
"""
import os, sys, hashlib, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OTHERS = (('scripting', '/home/olli/claude/starsiege-scripting/starsiege'), ('archive', '/home/olli/claude/starsiege-preservation'),
          ('lab', '/home/olli/claude/starsiege-lab'))
KINDS = (('docs', 'docs', '.md'), ('scripts', 'scripts', '.py'), ('skills', '.claude/skills', 'SKILL.md'))
SKIP = {'__pycache__', '.git', 'node_modules', '.venv', 'venv', 'superseded'}
OWN = {'HANDOFF.md', 'STATUS.md', 'PROGRESS_LOG.md', 'README.md', 'TOOL_INDEX.md', 'session_start.py'}   # each project's own file under a shared name
def sha(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()
def walk(base, end):
    out = []
    for dp, dn, fn in os.walk(base):
        dn[:] = [d for d in dn if d not in SKIP]
        out += [os.path.join(dp, f) for f in fn if f.endswith(end)]
    return out
def key(p, kind): return os.path.basename(os.path.dirname(p)) + '/SKILL.md' if kind == 'skills' else os.path.basename(p)
def main():
    a = sys.argv[1:]
    if any(x in ('-h', '--help') for x in a): print(__doc__); return 0
    want = a[a.index('--kind') + 1] if '--kind' in a and a.index('--kind') + 1 < len(a) else None
    differs = []; same = []
    for kind, sub, end in KINDS:
        if want and kind != want: continue
        mine = {}
        for p in walk(os.path.join(ROOT, sub), end): mine.setdefault(key(p, kind), p)
        if kind == 'skills':     # the skills we export for the others to install (tools/agent_kit): is their installed copy the current one
            for p in walk(os.path.join(ROOT, 'tools/agent_kit/skills'), end): mine.setdefault(key(p, kind), p)
        for who, base in OTHERS:
            ns = nd = 0
            for q in walk(os.path.join(base, sub), end) if os.path.isdir(os.path.join(base, sub)) else []:
                k = key(q, kind)
                if k not in mine or k in OWN: continue
                m = mine[k]
                if sha(m) == sha(q): ns += 1; same.append((who, kind, k, q))
                else:
                    nd += 1; newer = 'theirs newer' if os.path.getmtime(q) > os.path.getmtime(m) else 'ours newer'
                    differs.append((who, kind, k, q, os.path.getsize(m), os.path.getsize(q), newer))
            print('%-9s %-7s %3d of ours also there: %3d SAME, %2d DIFFERS' % (who, kind, ns + nd, ns, nd))
    for who, kind, k, q, sm, sq, newer in sorted(differs):
        print('DIFFERS  %-9s %-34s ours %6d B, theirs %6d B, %s  (%s)' % (who, k, sm, sq, newer, q))
    if '--same' in a:
        for who, kind, k, q in sorted(same): print('SAME     %-9s %-34s %s' % (who, k, q))
    print('%d copies held twice: %d equal ours, %d differ' % (len(same) + len(differs), len(same), len(differs)))
    return 0
sys.exit(main())
