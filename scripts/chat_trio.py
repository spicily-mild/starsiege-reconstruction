"""Write the chat-dispatcher helper trio as partial files (retail 1.000).

Many Starsiege-only files open with the same three out-of-line helpers that post a chat line through
ChatDispatcher::say (0x558490): Delayed (60 B, ret 0xc), B (56 B, ret 8), C (60 B, ret 0x10). They are the same
header helpers emitted in each file (first written in actionCoordinator_p1.cpp, simGuiChatRecieve_p7.cpp,
simGuiHudIntDamage_p0.cpp). This tool finds the unstarted copies through work/bsim/similar.csv (similarity >= 0.95
to a written copy), tells the three apart by the ret immediate of the retail code, and writes one partial file per
contiguous group: recon/program/code/chatHelpers_<addr>.cpp, plus its tools/swaps.txt line (only with --apply).

usage: .venv/bin/python -I scripts/chat_trio.py [--apply]
Score (2026-11-28): first run wrote the 8 groups found then; the gate is tools/check_state --full on the result
(see docs/PROGRESS_LOG.md 2026-11-28, 102nd).
"""
import csv, subprocess, sys, os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
KNOWN = {'0x4f58cc', '0x4f5908', '0x4f5940', '0x45915c', '0x459198', '0x4591d0', '0x524514', '0x524550', '0x524588'}
BODY = {
    'Delayed': ('int x2, float delay', 'x2, 0, delay, 0, 0'),
    'B': ('int x2', '0, x2, 0.0f, 0, 0'),
    'C': ('int x2, int x3, int x4', 'x2, 0, 0.0f, x3, x4'),
}
RET = {'0xc': 'Delayed', '8': 'B', '0x10': 'C'}


def kind(addr):
    out = subprocess.run([os.path.join(ROOT, '.venv/bin/python'), '-I', os.path.join(ROOT, 'scripts/retdis.py'),
                          addr, hex(int(addr, 16) + 64)], capture_output=True, text=True).stdout.splitlines()
    calls = any('0x558490' in l for l in out[:30])
    for l in out:
        p = l.split(None, 1)
        if len(p) == 2 and p[1].startswith('ret '):
            return RET.get(p[1].split()[1]) if calls else None
    return None


def main():
    apply = '--apply' in sys.argv
    st = {r['addr']: r for r in csv.DictReader(open(os.path.join(ROOT, 'tables/match_status.csv')))}
    cand = set()
    for r in csv.DictReader(open(os.path.join(ROOT, 'work/bsim/similar.csv'))):
        for a, b in ((r['addr'], r['match_addr']), (r['match_addr'], r['addr'])):
            if b in KNOWN and float(r['similarity']) >= 0.95 and st.get(a, {}).get('status') == 'unstarted':
                cand.add(a)
    groups, cur = [], []
    for a in sorted(cand, key=lambda x: int(x, 16)):
        if cur and int(a, 16) - int(cur[-1], 16) > 64:
            groups.append(cur); cur = []
        cur.append(a)
    if cur:
        groups.append(cur)
    swaps = open(os.path.join(ROOT, 'tools/swaps.txt')).read()
    for g in groups:
        kinds = [kind(a) for a in g]
        stem = 'chatHelpers_%s' % g[0][2:]
        cls = st[g[0]]['tu'].replace('class:', '')[:80]
        print(stem, cls, list(zip(g, kinds)))
        if None in kinds or not apply:
            continue
        lines = ['// Reconstruction (retail 1.000), Starsiege-only: the chat-dispatcher helpers that open a file of the class run %s,' % cls,
                 '// retail %s-%s. Written by scripts/chat_trio.py (2026-11-28): the same header helpers as simGuiChatRecieve_p7.cpp and' % (g[0], hex(int(g[-1], 16) + (56 if kinds[-1] == 'B' else 60))),
                 '// actionCoordinator_p1.cpp, emitted in each file; own names (GUESS 0.1, the 1999 names are unknown). The file name is a placeholder: the',
                 '// 1999 file is not decided. No _DATA.',
                 '#include "guiChatRecieve_p.h"', '']
        for a, k in zip(g, kinds):
            args, call = BODY[k]
            lines += ['// %s' % a,
                      'void chat%sSend%s(SimManager *manager, int sender, int target, const char *text, %s)' % (a[2:], k, args),
                      '{', '   ((ChatDispatcher *) manager->findObject(ChatDispatcherId))->say(sender, target, text, %s);' % call, '}', '']
        path = os.path.join(ROOT, 'recon/program/code/%s.cpp' % stem)
        open(path, 'w').write('\n'.join(lines))
        line = 'recon/program/code/%s.cpp %s' % (stem, g[0][2:])
        if line not in swaps:
            with open(os.path.join(ROOT, 'tools/swaps.txt'), 'a') as f:
                f.write(line + '\n')


main()
