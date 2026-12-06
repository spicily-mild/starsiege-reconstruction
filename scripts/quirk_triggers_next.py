"""Names the Borland quirks (docs/BORLAND_QUIRKS.md C-ids) that a retail function's instructions, or a draft's diff against it, point to.
usage: .venv/bin/python -I scripts/quirk_triggers.py 0xADDR [SIZE]            listing triggers: patterns in the retail function alone
       .venv/bin/python -I scripts/quirk_triggers.py --diff OBJ SYMBOL 0xADDR  hunk triggers (funcdiff --json rows, strict alignment) plus
                                                                              listing triggers on the retail rows inside a hunk (+-2 rows)
       .venv/bin/python -I scripts/quirk_triggers.py --rules                   the rule list: id, kind, evidence, the gate figures
       .venv/bin/python -I scripts/quirk_triggers.py --gate                    the gate below, with its table
  Output per hit: C-id, kind, retail address of the pattern, "try:" (the source form the row says decides it), the first 160 characters of the
  row (read from the .md at run time: the rows stay the one source; the tool quotes, it never rewrites). Importable:
  quirks_for(addr, size=None, obj=None, sym=None) -> list of (cid, kind, retail_addr, try_line, row_text).
A rule is data (RULES, first list below): (C-id, kind, predicate over the instruction rows, try line, evidence address, enabled).
Leaves out (last output line counts it): C-ids without a rule (116 of 140: most rows name a source form with no instruction pattern of
its own, or a pattern shared with a hundred functions); rules switched off by the gate; one hit per rule per function (the first row);
a hunk rule needs funcdiff's strict alignment (functions funcdiff cannot compile or place give no hunk hits).
A hunk trigger says "this kind of difference is the symptom of C-id": it is a pointer to a row to read, not a verdict.
Gate (2026-12-06, round 2 of 2; command: SS_WORK=work/t190/quirk_triggers .venv/bin/python -I scripts/quirk_triggers.py --gate, about 2 minutes;
the three hunk recalls: work/t190/quirk_triggers/recall_hunk.py c15 c137 c40): 25 rules (15 listing, 10 hunk), all enabled. Recall: 15 of 15 listing rules
fire on their evidence function; hunk recall 3 of 3 testable (C15, C137, C40: the losing spelling fires, the exact one gives no hit), 7 not testable
(C25 C28 C9 C27 C46 C50 C124: no losing spelling at hand; C9 and C28 fired on 0 of the 20 drafts, so they are unverified). Precision, listing: 20 swapped
functions (tu_report EXACT, >= 200 B, every 42nd of 850): median 0 quirks, max 3, no rule above 3/20; the same on 20 exact game-code functions
(function_names_recon): median 0, max 1. Precision, hunk: 20 draft_diff rows (every 5th, 3 skipped for no symbol): median 1 quirk, no rule above 6/20
(C25 6, C50 6). Round 1 had C27 8/20 and C9 8/20; round 2 tightened both (C27: condition chain before a register-only replace; C9: at most 3 hunks)
and made C15 count parameter spills in the first 12 rows.2026-12-06 (lead, after the run): C141 added, listing and hunk (lea in ours against mov+add in retail); --gate: the listing rule fires on its
evidence 0x49c5b0, 0 of 20 swapped and 0 of 20 game-code functions; the hunk rule fires on 0 of 20 drafts and on the two losing spellings it was
written from (Herc 0x49c5b0, projCollide 0x44bc58: their old drafts). --range LO HI: listing hits per function of a range (make_brief.py).
A listing run on an address without a retail size reads 0x80 bytes and says so on stderr (verifier's note).
2026-12-06 (lead, inventory of the 188th-190th): the 7 hunk rules without a recall test (C25 C28 C9 C27 C46 C50 C124) print `[hunk, NO RECALL TEST]`.
2026-12-06 (toolfin 192, recall tests for the 7 untested hunk rules; command: SS_WORK=work/t192/quirk_recall .venv/bin/python -I scripts/probes/quirk_recall_gate.py, about 2 minutes):
planted reversions (the winning spelling of the row undone by a text substitution in a scratch copy of the recon file, compiled, funcdiff, hunk to the rule): C25 C27 C28 C9 C50
C124 FIRE (6 of 7 with C124's row part c: `&Point3F(0,0,0)` against a named local); C46 does not fire (the retail delete of the ecx/edx loads is followed by `mov eax` before the call, the
rule wants the call next). C124 got a second pattern (the same instructions, registers and slots ignored, in another order inside one window of <= 12 rows holding a push and an xor).
C46's looser pattern (h_c46_loose, not registered) fires on the plant but on 4/20 drafts against 1/20: round 2 of 2 missed, the old rule stays and keeps the mark.
Drafts differ from run to run only by the compile timeouts of other agents; OLD and NEW are measured side by side in the gate.
"""
import os, sys, re, csv, json, bisect, subprocess, difflib, statistics
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv
except ImportError:
    _d = os.path.dirname(os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if os.path.exists(p)]
    if not _v or sys.prefix != sys.base_prefix: raise
    os.execv(_v[0], [_v[0]] + (['-I'] if sys.flags.isolated else []) + sys.argv)
import calibrate as c

R32 = r'(e[abcd]x|e[sd]i|e[bs]p)'
def rx(pat):
    """a listing predicate: the regex runs over the text of the rows (one `mnemonic operands` line each); -> row indexes of every match"""
    p = re.compile(pat, re.M)
    return lambda rows, text, st: [bisect.bisect_right(st, m.start()) - 1 for m in p.finditer(text)]
ANY = r'(?:[^\n]*\n)'

def p_zero_reg(rows, text, st):         # C69: one `xor R,R` then >= 5 stores of R (zeroed temporaries)
    out = []
    for i, (a, mn, op) in enumerate(rows):
        m = re.fullmatch(r'(e[abcd]x|e[sd]i), \1', op) if mn == 'xor' else None
        if not m: continue
        n = 0
        for a2, mn2, op2 in rows[i + 1:i + 40]:
            if re.match(r'mov (d?word|byte) ptr \[[^\]]*\], ' + m.group(1)[1:] + r'$|mov dword ptr \[[^\]]*\], ' + m.group(1) + '$', mn2 + ' ' + op2): n += 1
            elif op2.startswith(m.group(1) + ',') and mn2 != 'cmp': break
        if n >= 5: out.append(i)
    return out
def p_code_ptr(rows, text, st):         # C71: `mov R, <code address>; test R,R` : an `if (f)` on a function name
    out = []; lo, hi = 0x401000, 0x6b0000
    for i in range(len(rows) - 1):
        a, mn, op = rows[i]; m = re.fullmatch(R32 + r', (0x[0-9a-f]+)', op) if mn == 'mov' else None
        if m and lo <= int(m.group(2), 16) < hi and rows[i + 1][1:] == ('test', m.group(1) + ', ' + m.group(1)): out.append(i)
    return out

# C-id, kind, predicate, try line, evidence (retail address that must fire), enabled
RULES = [
 ('C8',  'listing', rx(r'^call 0x6a918f$'), 'typeid(*obj).name() with <typeinfo.h> where the Tribes text calls getClassName()', 0x580a44, 1),
 ('C13', 'listing', rx(r'^call 0x671af8$'), 'stricmp(a, b) in the source (strcmp is inlined, stricmp is a call)', 0x4e6678, 1),
 ('C141', 'listing', rx(r'^mov (e[a-d]x|e[sd]i), (?:e[a-d]x|e[sd]i)\nadd \1, 0x[0-9a-f]+\nmov (?:e[a-d]x|e[sd]i), dword ptr \[\1\]$'),
  'an inline called on an UNNAMED pointer (copy + add where a named local gives lea): no named `T *t`, write the expression at each use (x->getType() & MASK)', 0x49c5b0, 1),
 ('C18', 'listing', rx(r'^dec ' + R32 + r'\nj(?:le|g|l|ge)\b'), 'x = c ? a : b against if/else (a condition that shows as dec/jle)', 0x41d9c0, 1),
 ('C31', 'listing', rx(r'^mov ' + R32 + r', \w+\n(?:[^\n]*\n){0,2}test [^\n]*\nj\w+ [^\n]*\ninc \1$'), 'x == 0 ? A : B (constant loaded into edx first) against x ? B : A', 0x524ef8, 1),
 ('C37', 'listing', rx(r'^mov ecx, (?:9|0xd)\n' + ANY + r'{0,3}rep movsd'), 'TMat3F a = b; (flags, 9 dwords, p) against TMat3F a; a = b; (13 dwords)', 0x430cc4, 1),
 ('C38', 'listing', rx(r'^fld xword ptr'), 'long double literal: 1.0L / x.xxx (double divisor); (double) cast for fmul qword', 0x436804, 1),
 ('C40', 'listing', rx(r'^(?:dec|sub) (\w+)(?:, \w+)?\nje [^\n]*\ndec \1\nje'), 'switch (v) { case ..: } gives dec/je, an if chain gives cmp', 0x42ff44, 1),
 ('C41', 'listing', rx(r'^set\w+ ([abcd])l\nand e\1x, 1\ntest \1l, \1l$'), 'bool dead = (flags & x) != 0; if (!dead) (setne/and/test), against a direct test', 0x450448, 1),
 ('C49', 'listing', rx(r'^sub ' + R32 + r', \w+\njb [^\n]*\n(?:add|sub) \1, [-\w]+\n(?:(?:add|sub) \1, [-\w]+\n)?(?:jb|je|jbe|jae) '), 'a switch over ranges: bodies in source order', 0x4740c8, 1),
 ('C51', 'listing', rx(r'^xor ' + R32 + r', \1\njmp [^\n]*\nmov \1, 1\ntest \1, \1$'), 'an inline returning int (not bool): mov 1 / xor / test', 0x46eed0, 1),
 ('C54', 'listing', rx(r'^fst (?:d|q)word ptr [^\n]*\nfstp st\(0\)$'), 'float len = (d -= np).len(); (used compound assignment) against two statements', 0x48f5f0, 1),
 ('C63', 'listing', rx(r'^or ' + R32 + r', 0xffffffff\n(?:[^\n]*\n){0,3}add \1, \w+$'), 'result = -1; ... result += 2; (= 1 gives mov eax,1)', 0x5042a0, 1),
 ('C69', 'listing', p_zero_reg, 'int zero = 0; int dN = zero; per zeroed temporary (one xor, many stores)', 0x4ff550, 1),
 ('C70', 'listing', rx(r'^xor ' + R32 + r', \1\njmp [^\n]*\nmov \1, 1\ntest [abcd]l, [abcd]l$'), 'an inline bool member on a temporary: ((T *) f())->isX() against a named local pointer', 0x4592fc, 1),
 ('C71', 'listing', p_code_ptr, 'if (f) with an inline function name f (missing parentheses): f is emitted as a communal', 0x45a5e8, 1),
]

# hunk rules: predicate(h) -> retail row indexes. h: cmp, ret (json rows), ops (SequenceMatcher opcodes on the strict text n0),
# slots_only (equal at -s), regs_only (equal at -S, not at -s)
_SPILL = re.compile(r'^(dword ptr \[(ebp|esp)[^\]]*\], e\w\w|e\w\w, dword ptr \[(ebp|esp)[^\]]*\])$')
def _ch(h):
    return [o for o in h['ops'] if o[0] != 'equal']
def _jcc(r): return r[1].startswith('j') and r[1] != 'jmp'
def h_c15(h):       # more parameter spills (ecx/edx stored to the frame) among the first 12 rows in ours than in retail
    n = lambda rr: sum(r[1] == 'mov' and bool(re.match(r'^dword ptr \[ebp - (?:0x)?\w+\], e[cd]x$', r[2])) for r in rr[:12])
    return [0] if n(h['cmp']) > n(h['ret']) else []
def h_c25(h):
    return [j1 for t, i1, i2, j1, j2 in _ch(h) if t in ('delete', 'insert') and i1 >= 10 and i2 - i1 + j2 - j1 <= 3 and
            all(r[1] == 'mov' and _SPILL.match(r[2]) for r in h['cmp'][i1:i2] + h['ret'][j1:j2])]
def h_c28(h): return [min(j1 for t, i1, i2, j1, j2 in _ch(h))] if h['slots_only'] and _ch(h) else []
def h_c137(h):
    if not h['regs_only']: return []
    for t, i1, i2, j1, j2 in _ch(h):
        if j1 > 0 and any(_jcc(r) for r in h['ret'][max(0, j1 - 12):j1]): return [j1]
    return []
def h_c27(h):       # a register-only replace right after a condition chain (two conditional jumps within 3 rows of each other)
    out = []
    for t, i1, i2, j1, j2 in _ch(h):
        if t == 'replace' and i2 - i1 == j2 - j1 and all(a[6] == b[6] for a, b in zip(h['cmp'][i1:i2], h['ret'][j1:j2])):
            ix = [k for k in range(max(0, j1 - 5), j1) if _jcc(h['ret'][k])]
            if any(y - x <= 3 for x, y in zip(ix, ix[1:])): out.append(j1)
    return out
def _nums(s): return re.findall(r'0x[0-9a-f]+|\b\d+\b', s)
def h_c9(h):       # the only differences are one operand: a member displacement, or a pushed constant (an allocation size)
    out = []
    if len(_ch(h)) > 3: return out
    for t, i1, i2, j1, j2 in _ch(h):
        if t != 'replace' or i2 - i1 != j2 - j1 or i2 - i1 > 3: continue
        pr = list(zip(h['cmp'][i1:i2], h['ret'][j1:j2]))
        if all(a[1] == b[1] for a, b in pr) and any(
            re.sub(r'0x[0-9a-f]+', '#', a[2]) == re.sub(r'0x[0-9a-f]+', '#', b[2]) and a[2] != b[2] and
            (re.search(r'\[e(?!bp|sp)\w\w[+ ]', a[2]) or a[1] == 'push') and not re.search(r'\[e[bs]p', a[2]) for a, b in pr): out.append(j1)
    return out
def h_c46(h):
    return [j1 for t, i1, i2, j1, j2 in _ch(h) if t == 'delete' and all(r[1] in ('mov', 'xor', 'lea') and re.match(r'^e[cd]x,', r[2]) for r in h['cmp'][i1:i2])
            and i2 < len(h['cmp']) and h['cmp'][i2][1] == 'call']
def h_c46_loose(h):  # NOT registered (2026-12-06, round 2 of 2 missed its precision gate: 4/20 drafts against 1/20): the call may follow the other argument loads
    out = []; ops = h['ops']   # (<= 2 rows) inside the equal block after the delete. It fires on the planted reversion (a (int, int, float) callee), which the registered rule misses.
    for k, (t, i1, i2, j1, j2) in enumerate(ops):
        if t == 'delete' and i2 - i1 <= 2 and all(r[1] in ('mov', 'xor', 'lea') and re.match(r'^e[cd]x,', r[2]) for r in h['cmp'][i1:i2]) and k + 1 < len(ops) and ops[k + 1][0] == 'equal':
            e = ops[k + 1]
            if any(h['cmp'][x][1] == 'call' for x in range(i2, min(i2 + 3, e[2]))): out.append(j1)
    return out
def h_c50(h):
    out = []
    for t, i1, i2, j1, j2 in _ch(h):
        a, b = h['cmp'][i1:i2], h['ret'][j1:j2]
        if sum(r[1] == 'push' for r in a) != sum(r[1] == 'push' for r in b) or \
           any(x[1] == 'ret' and y[1] == 'ret' and x[2] != y[2] for x in a for y in b) or \
           (j1 > 0 and h['ret'][j1 - 1][1] == 'call' and (bool(b) and b[0][1] in ('movsx', 'movzx') or bool(a) and a[0][1] in ('movsx', 'movzx')) and t != 'replace'):
            out.append(j1)
    return out
def h_c124(h):
    out = []
    for t, i1, i2, j1, j2 in _ch(h):
        if t == 'replace' and i2 - i1 == j2 - j1:
            for a, b in zip(h['cmp'][i1:i2], h['ret'][j1:j2]):
                if a[1] == b[1] == 'cmp' and a[2] != b[2] and ', '.join(reversed(a[2].split(', '))) == b[2]: out.append(j1)
    ch = _ch(h)                  # 2026-12-06 (b, c of the row): the same instructions (registers and slots ignored) in another order across ONE window
    if not out and ch:           # of changed hunks (<= 12 rows each side) that holds a push and an `xor R,R` (call-argument temporaries built in another place)
        j1, j2 = min(o[3] for o in ch), max(o[4] for o in ch); i1, i2 = min(o[1] for o in ch), max(o[2] for o in ch)
        if j2 - j1 <= 12 and i2 - i1 <= 12 and j2 - j1 >= 4:
            a, b = h['cmp'][i1:i2], h['ret'][j1:j2]
            if sorted(r[6] for r in a) == sorted(r[6] for r in b) and any(r[1] == 'push' for r in b) and any(r[1] == 'xor' for r in b): out.append(j1)
    return out
def h_c40(h):
    out = []
    for t, i1, i2, j1, j2 in _ch(h):
        a, b = h['cmp'][i1:i2], h['ret'][j1:j2]
        if (any(r[1] == 'cmp' and re.match(r'^\w+, 1$', r[2]) for r in a) and any(r[1] == 'dec' for r in b)) or \
           (any(r[1] == 'dec' for r in a) and any(r[1] == 'cmp' and re.match(r'^\w+, 1$', r[2]) for r in b)): out.append(j1)
    return out
def h_c141(h):     # ours `lea rA,[rB+N]` where retail has `mov rA,rB` / `add rA,N` (added by the lead 2026-12-06, 190th)
    out = []
    for t, i1, i2, j1, j2 in _ch(h):
        ns = [m.group(1) for r in h['cmp'][i1:i2] if r[1] == 'lea' for m in [re.search(r'\+ (0x[0-9a-f]+|\d+)\]$', r[2])] if m]
        for k in range(j1, j2 - 1):
            x, y = h['ret'][k], h['ret'][k + 1]
            if x[1] == 'mov' and y[1] == 'add' and re.match(r'^e\w\w, e\w\w$', x[2]) and y[2].split(', ')[0] == x[2].split(', ')[0] and y[2].split(', ')[-1] in ns: out.append(k)
    return out
HRULES = [
 ('C141', 'hunk', h_c141, 'lea in ours, mov+add in retail: the pointer has a NAME in ours; delete the local (and a named BitSet32) and write the expression at each use', None, 1),
 ('C15', 'hunk', h_c15, 'remove the statement that only names a parameter (`manager;`): it makes Borland spill the parameter', None, 1),
 ('C25', 'hunk', h_c25, 'a value spilled on one side only: change how often/where it is used (weighted use count decides the ~30 register variables)', None, 1),
 ('C28', 'hunk', h_c28, 'only stack slots differ: read funcdiff --slots; declared array sizes and the order/scope of locals decide the frame', None, 1),
 ('C137', 'hunk', h_c137, 'register-only difference after a join: name a value as a block-local pointer in an EARLIER block', None, 1),
 ('C27', 'hunk', h_c27, 'register differs near a compound condition: nested ifs against &&, or a named copy built before the object is loaded', None, 1),
 ('C9', 'hunk', h_c9, 'one operand differs (member offset / allocation size / push N before new): a class-layout difference, not a spelling', None, 1),
 ('C46', 'hunk', h_c46, 'ecx/edx loaded before a call in ours only: the callee declaration is too wide (fewer parameters)', None, 1),
 ('C50', 'hunk', h_c50, 'pushes, ret N or result width differ: read the signature from the callee (last stack parameter at [ebp+8])', None, 1),
 ('C124', 'hunk', h_c124, 'compare operands reversed: unsigned/int operand types, or the arm order of an if/else chain', None, 1),
 ('C40', 'hunk', h_c40, 'dec vs cmp r,1: switch (v) { case 1: ... } gives dec, if (v == 1) gives cmp', None, 1),
]
RULES = RULES + HRULES
UNTESTED = {'C46'}   # hunk rules whose planted reversion (scripts/probes/quirk_recall_gate.py) does not fire: printed with the mark NO RECALL TEST
GATE_FIGURES = {'C8': 'recall FIRES on 0x580a44; 0/20 swapped (tu_report), 0/20 game code', 'C13': 'recall FIRES on 0x4e6678; 1/20 swapped (tu_report), 2/20 game code', 'C18': 'recall FIRES on 0x41d9c0; 2/20 swapped (tu_report), 0/20 game code', 'C31': 'recall FIRES on 0x524ef8; 0/20 swapped (tu_report), 1/20 game code', 'C37': 'recall FIRES on 0x430cc4; 2/20 swapped (tu_report), 0/20 game code', 'C38': 'recall FIRES on 0x436804; 2/20 swapped (tu_report), 1/20 game code', 'C40': 'recall PASS (Tank::read 0x4369f0 with if (v == 1)); 1/20 drafts', 'C41': 'recall FIRES on 0x450448; 2/20 swapped (tu_report), 1/20 game code', 'C49': 'recall FIRES on 0x4740c8; 0/20 swapped (tu_report), 0/20 game code', 'C51': 'recall FIRES on 0x46eed0; 1/20 swapped (tu_report), 0/20 game code', 'C54': 'recall FIRES on 0x48f5f0; 0/20 swapped (tu_report), 0/20 game code', 'C63': 'recall FIRES on 0x5042a0; 0/20 swapped (tu_report), 0/20 game code', 'C69': 'recall FIRES on 0x4ff550; 0/20 swapped (tu_report), 0/20 game code', 'C70': 'recall FIRES on 0x4592fc; 1/20 swapped (tu_report), 2/20 game code', 'C71': 'recall FIRES on 0x45a5e8; 0/20 swapped (tu_report), 0/20 game code', 'C15': 'recall PASS (PlayerAddEvent::pack 0x421928 with `manager; ps;`); 1/20 drafts', 'C25': 'recall PASS (planted: vehicleOrders_p17b zoneSlot = zoneSlot; OrderAttack::update 0x4ace84); 5/20 drafts', 'C28': 'recall PASS (planted: SaveGameRest compactSlots 0x557178 with p[3]; b[3]); 0/20 drafts', 'C137': 'recall PASS (applyList 0x495794 without the block-local; the exact file gives no hit); 0/20 drafts', 'C27': 'recall PASS (planted: GuiFancyList::onMouseUp 0x4f8860 with one && chain); 1/20 drafts', 'C9': 'recall PASS (planted: Turret::onAdd 0x44347c reads timeNow for fld_1024); 0/20 drafts', 'C46': 'recall MISS (planted: Turret::onAdd with a (int, int, float) callee: the delete is followed by mov eax before the call; h_c46_loose fires on it but fired on 4/20 drafts against 1/20); 1/20 drafts', 'C50': 'recall PASS (planted: Turret::onAdd 0x44347c with a callee of five parameters); 3/20 drafts', 'C124': 'recall PASS (planted: OrderGuard::update 0x4aca9c with a named Point3F zero3, row part c; part a: the compare order did not change the bytes in applyOrderAttack/OrderAttack::update, part b: the blocks swapped give a branch-layout hunk the rule does not name); 2/20 drafts'}      # 2026-12-06, toolfin 192 (hunk recall from scripts/probes/quirk_recall_gate.py; earlier figures: --gate round 2 of the 190th; hunk recall from work/t190/quirk_triggers/recall_hunk.py)
DISABLED = set()                # filled from the gate (round 2): C-ids whose precision missed the gate

def quirk_row(cid):
    for l in open(ROOT + '/docs/BORLAND_QUIRKS.md', errors='replace'):
        if l.startswith('| %s |' % cid): return re.sub(r'\*+', '', l.split('|', 3)[2]).strip()[:160]
    return ''

def rows_of(addr, size=None):
    if size is None:
        size = (c.retail_sizes() or {}).get(addr)
        if not size: size = 0x80; sys.stderr.write('note: no retail size for %#x: only the first 0x80 bytes are read (give SIZE)\n' % addr)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); b = c.retail_bytes(c.load_exe(), addr, size); out = []
    o = 0
    while o < len(b):
        got = list(md.disasm(b[o:], addr + o))
        if not got: o += 1; continue
        for i in got: out.append((i.address, i.mnemonic, i.op_str)); o = i.address + i.size - addr
        if o >= len(b): break
    return out
def listing_hits(rows, only=None, skip=()):
    text = ''; st = []
    for a, mn, op in rows: st.append(len(text)); text += (mn + ' ' + op).strip() + '\n'
    out = []
    for cid, kind, pred, tr, ev, en in RULES:
        if kind != 'listing' or cid in DISABLED or cid in skip: continue
        idx = [i for i in pred(rows, text, st) if 0 <= i < len(rows) and (only is None or i in only)]
        if idx: out.append((cid, 'listing', rows[idx[0]][0], tr))
    return out
def diff_rows(obj, sym, addr, size=None):
    p = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/funcdiff.py', obj, sym, '%#x' % addr] + (['%d' % size] if size else []) + ['--json'],
                       capture_output=True, text=True, errors='replace')
    try: return json.loads(p.stdout.strip().splitlines()[-1])
    except Exception: return None
def hunk_hits(d):
    A, B = d['compiled'], d['retail']
    n = lambda rr, k: [r[k] for r in rr]
    ops = difflib.SequenceMatcher(None, n(A, 4), n(B, 4), autojunk=False).get_opcodes()
    h = {'cmp': A, 'ret': B, 'ops': ops, 'slots_only': n(A, 5) == n(B, 5) and n(A, 4) != n(B, 4),
         'regs_only': n(A, 6) == n(B, 6) and n(A, 5) != n(B, 5)}
    out = []; rng = set()
    for t, i1, i2, j1, j2 in ops:
        if t != 'equal': rng |= set(range(max(0, j1 - 2), min(len(B), j2 + 2)))
    for cid, kind, pred, tr, ev, en in RULES:
        if kind != 'hunk' or cid in DISABLED: continue
        idx = [j for j in pred(h) if 0 <= j < len(B)] if ops else []
        if idx: out.append((cid, 'hunk', B[idx[0]][0], tr))
    return out, rng

def quirks_for(addr, size=None, obj=None, sym=None):
    rows = rows_of(addr, size); res = []; rng = None
    if obj and sym:
        d = diff_rows(obj, sym, addr, size)
        if d:
            hh, rng = hunk_hits(d); res += hh
            ra = {r[0]: i for i, r in enumerate(d['retail'])}
            rows = [(r[0], r[1], r[2]) for r in d['retail']]
    only = rng if rng is not None else None
    res += listing_hits(rows, only)
    return [(cid, k, a, tr, quirk_row(cid)) for cid, k, a, tr in res]

def _sample_exact(n=20):
    r = [x for x in csv.DictReader(open(ROOT + '/tables/tu_report.csv')) if x['verdict'] == 'EXACT' and x['retail_addr'].startswith('0x') and int(x['retail_size'] or 0) >= 200]
    r.sort(key=lambda x: int(x['retail_addr'], 16)); step = len(r) // n
    return [(int(x['retail_addr'], 16), int(x['retail_size'])) for x in r[::step][:n]], len(r), step

def gate():
    sample, tot, step = _sample_exact(); print('precision sample: tu_report.csv EXACT, retail_size >= 200, sorted by address: %d rows, every %dth, first 20' % (tot, step))
    print(' '.join('%x' % a for a, s in sample))
    fires = {}; per = []
    for a, s in sample:
        h = listing_hits(rows_of(a, s)); per.append(len(h))
        for cid, k, ad, tr in h: fires.setdefault(cid, []).append(a)
    print('listing quirks per function: median %s, max %d, counts %s' % (statistics.median(per), max(per), per))
    sz = c.retail_sizes(); ex = sorted({int(r['addr'], 16) for r in csv.DictReader(open(ROOT + '/tables/function_names_recon.csv')) if r['evidence'].startswith('exact')})
    ex = [x for x in ex if sz.get(x, 0) >= 200]; sup = ex[::len(ex) // 20][:20]; f2 = {}; per2 = []
    for x in sup:
        h = listing_hits(rows_of(x, sz[x])); per2.append(len(h))
        for cid, k, ad, tr in h: f2.setdefault(cid, []).append(x)
    print('supplement (game code): function_names_recon.csv rows "exact...", size >= 200, sorted, %d rows, every %dth, first 20: median %s, max %d' % (len(ex), len(ex) // 20, statistics.median(per2), max(per2)))
    print(' '.join('%x' % x for x in sup))
    print('%-5s %-8s %-9s %-12s %s' % ('rule', 'kind', 'evidence', 'fires/20', 'status'))
    for cid, kind, pred, tr, ev, en in RULES:
        if kind != 'listing': continue
        hit = 'FIRES' if ev and any(x[0] == cid for x in listing_hits(rows_of(ev), skip=())) else 'MISS'
        n = len(fires.get(cid, []))
        n2 = len(f2.get(cid, []))
        print('%-5s %-8s %-9s %2d/20 %-5s game %2d/20 %-5s recall %s  %s' % (cid, kind, '%#x' % ev if ev else '-', n, 'OVER' if n > 10 else 'ok', n2, 'OVER' if n2 > 10 else 'ok', hit, 'DISABLED' if cid in DISABLED else ''))

def _sym(name):
    last = name.split('::')[-1]; cls = name.split('::')[-2] if '::' in name else ''
    return ('@' + cls + '@$bctr') if last == cls else ('@' + cls + '@$bdtr') if last == '~' + cls else last

def gate_hunk(n=20):
    """hunk precision: every 5th draft_diff row of the open-ranges survey, the next row when its file does not compile or has no such symbol"""
    out = os.path.join(ROOT, os.environ.get('SS_WORK', 'work/t190/quirk_triggers').rstrip('/'), 'gate'); os.makedirs(out, exist_ok=True)
    rows = [r for r in csv.DictReader(open(ROOT + '/recon/notes/reports/open_ranges_survey2_2026-12-05.csv')) if r['state'] == 'draft_diff']
    flags = c.SETS['base'] if hasattr(c, 'SETS') else c.BASE; objs = {}; skipped = {}; fires = {}; used = []; i = 4
    sizes = c.retail_sizes()
    while len(used) < n and i < len(rows):
        r = rows[i]; i += 1; skipped['last'] = False
        src = os.path.join(ROOT, r['file'])
        if r['file'] not in objs:
            objs[r['file']] = None
            for _ in range(2):
                try: objs[r['file']] = c.compile_at(src, out, flags); break
                except subprocess.TimeoutExpired: skipped['timeout_retry'] = skipped.get('timeout_retry', 0) + 1
        if not objs[r['file']]: skipped['no compile'] = skipped.get('no compile', 0) + 1; skipped['last'] = True; continue
        a = int(r['addr'], 16); d = diff_rows(objs[r['file']], _sym(r['name']), a, sizes.get(a))
        if not d:                                                            # 2026-12-06: scripts/symfind.py before the row is skipped (never a guess of it)
            try:
                import symfind
                sf, how, _c = symfind.find(objs[r['file']], a, r['name'] or None, sizes.get(a), src, placement=False)
                if sf and not how.startswith('guess'): d = diff_rows(objs[r['file']], sf, a, sizes.get(a)); skipped['found by symfind'] = skipped.get('found by symfind', 0) + (1 if d else 0)
            except Exception as e: skipped['symfind error %s' % type(e).__name__] = skipped.get('symfind error %s' % type(e).__name__, 0) + 1
        if not d: skipped['no symbol/rows'] = skipped.get('no symbol/rows', 0) + 1; skipped['last'] = True; continue
        hh, rng = hunk_hits(d); lh = listing_hits([(x[0], x[1], x[2]) for x in d['retail']], rng)
        used.append((r['addr'], r['name'][:30], [x[0] for x in hh + lh])); i += 4
        for x in hh + lh: fires.setdefault(x[0], []).append(r['addr'])
    skipped.pop('last', None)
    print('hunk sample: %d draft_diff rows (every 5th, next row on a skip); skipped %s' % (len(used), skipped or 'none'))
    for u in used: print('  ', u[0], u[1], u[2])
    print('quirks per draft: median %s' % statistics.median([len(set(u[2])) for u in used]))
    for cid, kind, *_ in RULES:
        if kind == 'hunk': n_ = len(fires.get(cid, [])); print('%-5s hunk    %2d/%d %s' % (cid, n_, len(used), 'OVER' if n_ > len(used) / 2 else 'ok'))
    for cid in sorted(fires):
        if cid not in [r[0] for r in RULES if r[1] == 'hunk']: print('%-5s listing-in-hunk %d/%d' % (cid, len(fires[cid]), len(used)))

def main(a):
    if not a or a[0] in ('-h', '--help'): print(__doc__); return
    if a[0] == '--rules':
        for cid, kind, pred, tr, ev, en in RULES: print('%-5s %-8s %s\n      try: %s' % (cid, kind, GATE_FIGURES.get(cid, 'no gate figure') + ('' if cid not in DISABLED else '  DISABLED'), tr))
        print('%d rules, %d disabled' % (len(RULES), len(DISABLED))); return
    if a[0] == '--gate': gate(); return gate_hunk()
    if a[0] == '--range':                 # every retail function that starts in [LO, HI): one line per hit (for make_brief.py; lead, 2026-12-06)
        lo, hi = int(a[1], 16), int(a[2], 16); n = 0; sz = c.retail_sizes() or {}
        for ad in sorted(x for x in sz if lo <= x < hi):
            for cid, k, at, tr, row in quirks_for(ad, sz[ad]): print('%#x  %-5s at %#x  try: %s' % (ad, cid, at, tr)); n += 1
        print('%d hit(s) in %d functions of %#x-%#x (listing triggers only; %d of the C rows have a rule; the row text: grep "^| CNN " docs/BORLAND_QUIRKS.md)' % (
            n, len([x for x in sz if lo <= x < hi]), lo, hi, len(set(r[0] for r in RULES)))); return
    if a[0] == '--diff':
        obj, sym, addr = a[1], a[2], int(a[3], 16); res = quirks_for(addr, int(a[4]) if len(a) > 4 else None, obj, sym)
    else: res = quirks_for(int(a[0], 16), int(a[1], 0) if len(a) > 1 else None)
    if a[0] == '--diff':
        full = len(listing_hits(rows_of(addr, int(a[4]) if len(a) > 4 else None))); kept = len([r for r in res if r[1] == 'listing'])
        print('listing triggers outside any hunk (+-2 rows): %d dropped' % (full - kept))
    for cid, k, ad, tr, row in res: print('%s [%s] at %#x\n    try: %s\n    row: %s' % (cid, k + (', NO RECALL TEST' if k == 'hunk' and cid in UNTESTED else ''), ad, tr, row))
    nrules = len([r for r in RULES if r[0] not in DISABLED])
    print('%d quirk(s) named; left out: %d C-ids have no rule, %d rules disabled by the gate, one hit per rule' % (len(res), 141 - len(set(r[0] for r in RULES)), len(DISABLED)))
if __name__ == '__main__': main(sys.argv[1:])
