#!/usr/bin/env python3
"""Move ONE exact function from a draft into a partial file, and change the file and its tools/swaps.txt line in the same call, only when `swap_preflight.py` passes (WORK_PACKAGES 4a, STATUS T1; skill starsiege-only step 2b).

usage (repo root):
  python3 -I scripts/part_move.py DRAFT 0xADDR PART [--note TEXT] [--include LINE]... [--sig TEXT] [--carry NAME]... [--data HEX] [--date YYYY-MM-DD] [-n]
DRAFT and PART are source files in a folder named `code` (recon/<library>/code/); PART without a folder is taken beside DRAFT; a PART
that does not exist is made (head comment, the draft's #include lines above the function, the function) and gets a new swaps line.
  --note TEXT      why it is exact now; goes into the draft's "moved to" line (and a new part's head)
  --include LINE   a line the part needs, verbatim (an #include with its comment, or an extern declaration); added after the part's
                   last #include unless the part already has it. Repeat for more lines.
  --sig TEXT       the draft has no `// 0xADDR` line above the function (a copy of a Tribes file): the unique column-0 line that contains TEXT and
                   is followed by a function body names the block; the tool writes the `// 0xADDR Qualified::name` line itself (refused when
                   none or several lines match)
  --carry NAME     copy the top-level declaration NAME from the draft into the part, once: struct/class/union/enum definition, typedef, extern
                   line, static/inline function (the comment lines right above it come along); a global one after the part's includes, one
                   inside a namespace right before the moved block. Repeat for more. When the test compile fails the tool names the identifiers
                   the compiler objects to and says which of them the draft declares (pass those with --carry).
  --data HEX       the swaps line's _DATA address when the move changes it (else the line's other fields stay as they are)
  --date           the date written into the comments (default: today)
  -n               dry run: everything but the three writes; prints the diffs
What it does, in this order:
  1 block      the function block of DRAFT: the line `// 0xADDR ...`, its further comment lines, the signature, to the first column-0 `}`.
  2 part       the block goes into PART in address order of the `// 0xADDR` blocks there (a blank line between); --include lines.
  3 preflight  the new PART is written as a TEST COPY (work/part_move/<stem>/code/) and `swap_preflight.py` runs on it against a copy of
               the swaps list in which the copy stands for PART (new start address when the function now comes first). 5 s.
  4 on PASS    the head comment's `retail 1.000 0xA-0xB` becomes the placed text range (only when A was the part's old start; a comment
               edit after the preflight, same line count); then PART, DRAFT (the block becomes ONE line `// 0xADDR NAME: exact since
               DATE (NOTE), moved to PART`) and the swaps line are written within the same second and read back from disk.
     on FAIL   nothing is written; the preflight's output is printed; the test copy stays for a look.
First line: `PART_MOVE PASS ...`, `PART_MOVE FAIL ...` or `PART_MOVE REFUSED: reason`; exit status 0 / 1 / 2.
Refused: tools/check_state is running (work/.check_state.lock); DRAFT is itself a swapped file (two swaps would change: by hand); PART
exists without an active swaps line (parked); PART already holds a block at ADDR; no or several function blocks at ADDR in DRAFT.
Not done here (say it in the report): the body edit that makes the function exact comes BEFORE this tool; the free text of an existing
part's head comment is not rewritten, only its range and a recognisable name list (see 2026-12-06); a declaration the draft does not hold (an
extern the hand move invented, a changed header) is passed with --include; a PASS is the preflight's PASS, the proof is
`tools/check_state --full` (commit_both.py --check). SS_SWAPS / SS_WORK as swap_preflight.py; SS_PM_TEST = another folder for the test copy (default work/part_move; added 2026-12-06 so that
a gate can run the tool on scratch mirrors: DRAFT, PART and the swaps list were already free).

Changes 2026-12-06 (the 191st, part_move.py): (1) --sig. (2) --carry and the missing-identifier report (also the names on the lines the
compiler objects to that the draft declares, e.g. NamedEntry behind "Type name expected"); a new part whose block sits inside a column-0
`namespace X {` of the draft gets the same namespace around it. (3) a trailing `//` comment on the signature, the `{` or the `}` line no longer
gives "0 function blocks" (the old test `endswith(';')` read a comment ending in `;` as a declaration). (4) a head range followed by
`: a, b)` or ` (a, b)` gets the moved name in address order among the listed names that are blocks of the part (else last), as `NAME since DATE`;
any other head keeps the printed reminder. Gate (scripts/probes/part_move_next_gate.py, one command, about 2 min, prints GATE PASSED): (a) the old
gate's four cases with the new tool: block, draft, swaps 4 of 4, whole part 2 of 4 as before; (b1) snowfall.cpp 0x54b7c8 --sig: old REFUSED,
new finds the block; preflight FAIL as it is (1 of 40 B of _DATA differs at 0x6e7003: the known data problem); (b2) hostDelegate of recon 1aa5360
into a new part: without --carry the compile fails and names ActiveArrayAcc_hd and NamedEntry; with --carry NamedEntry --carry ActiveArrayAcc_hd
the _TEXT (561 B) equals the committed hostDelegate_x1f.cpp's, fixup bytes masked; its preflight still FAILS on an unresolved external (the
draft body calls the stand-in setMode, which the hand move changed to setNumCols: a body edit, not the tool's); (b3) three of four seeded comment
variants were refused by the old tool, the new one gives the same part text as the plain draft in 4 of 4; (b4) colon and paren list forms, a name
that must go before a listed one, an unrecognised head: 4 of 4; (c) five historical moves (vehicle_m3a 0x46eed0, fearGuiTextFormat_p2 0x5000e4,
herc_p1e 0x49c2e0, tank_p1e 0x43080c, hercf_w10_p4 0x49f33c) rebuilt from git on mirrors: old and new give the same part, draft, swaps list,
first line and status, 5 of 5, all PASS; (d) real recon/ and tools/swaps.txt unchanged. Left out: --carry of a declaration inside a class,
of a macro, of a `static` data definition; a carried declaration that itself needs others (call --carry again, the report names them); the
namespace wrap only for NEW parts (an existing part's structure is kept); head lists with free text ("slot 1 write", "one function").

Fix 2026-12-05 (185th): the test copy gets the part's sibling headers (`#include "code/X.h"`). Gate: the 185th Tank move 0x432790 into tank_p2e,
which failed with "Unable to open include file" before, now PASSES with the hand move's result (2 of 2 functions exact, 1,147 B); 1 of 1.
Gate (2026-11-30, scripts/probes/part_move_gate.py; known truth: the four hand moves of recon a5b7adf..0f4b6f9 and the swaps lines of
55f0636: Orbit 0x405518 into a NEW part, Fly 0x48c0dc before a part's first function, Tank 0x430730 and Herc 0x49c204 appended).
SCORE, round 2 of 2 (the stop): the tool's own preflight PASS in 4 of 4; byte-identical to the committed state: the moved block 4 of 4,
the whole draft 4 of 4 (the "moved to" line), the whole swaps list 4 of 4 (Orbit: the new line between p3 and p4; Fly: 48c300 -> 48c0dc),
the head range 4 of 4, the WHOLE part 2 of 4 (Tank, Herc: their heads list the functions as `0xA-0xB: name)` and get `, NAME since
DATE`; round 1: 0 of 4). Not reproduced: Fly, 5 lines (two head lines of free text "This part holds ..." stay as they were; the
--include line lands after the last #include, the hand put it one line higher); Orbit, the new part, 11 lines (the head is the tool's
two lines, not the lead's three; it takes all 9 #include lines the draft has above the function, the hand kept 4 of them: both compile
to the retail bytes). Fail and refuse paths on the Herc test tree: a function that is not next to the part (constructor 0x49adf4):
PART_MOVE FAIL with the preflight's three reasons; the same move twice, a swapped file as DRAFT, an address without a block: REFUSED;
no file changed in all four (md5). One move: 5 to 6 s. Of today's 555 active part lines 429 have a head range and 409 start it at
the swaps address (the tool corrects those; 60 of them in the name-list form); for the others it says what it left.
Gate as written ("the four moves reproduced byte for byte"): met for what the tool owns (block, draft, swaps line, range), 2 of 4 for
the whole part file: the head text of a part stays the lead's to check after a move (the tool prints the reminder)."""
import datetime, difflib, glob, os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SWAPS = os.environ.get('SS_SWAPS') or 'tools/swaps.txt'
SWAPS = SWAPS if os.path.isabs(SWAPS) else os.path.join(ROOT, SWAPS)
TEST = os.environ.get('SS_PM_TEST') or 'work/part_move'                  # 2026-12-06: the test copy's folder (default off: work/part_move)
TEST = TEST if os.path.isabs(TEST) else os.path.join(ROOT, TEST)
LOCK = os.path.join(ROOT, 'work/.check_state.lock')
ADDR_RE = re.compile(r'// (0x[0-9a-fA-F]{5,8})\b')
RANGE_RE = re.compile(r'([Rr]etail (?:1\.000 )?)0x([0-9a-fA-F]+)-0x([0-9a-fA-F]+)')
LIST_RE = re.compile(r'(: | \()((?:[~\w:]+, )*[~\w:]+)\)')    # `0xA-0xB: name, name)` or `0xA-0xB (name, name)`: the head lists the part's functions by name
INC_RE = re.compile(r'\s*#\s*include\s*[<"]([^>"]+)[>"]')
PLACE_RE = re.compile(r'placement pass OK: text \[(0x[0-9a-f]+), (0x[0-9a-f]+)\)')
rel = lambda p: os.path.relpath(p, ROOT)


class Refused(Exception): pass


def read(path):
    """-> (lines without line ends, True when the file has CRLF line ends). Bytes are kept (latin-1)."""
    t = open(path, encoding='latin-1', newline='').read()
    crlf = '\r\n' in t
    if crlf and t.count('\r\n') != t.count('\n'): raise Refused('%s has mixed line ends' % rel(path))
    return t.replace('\r\n', '\n').split('\n'), crlf


def text_of(lines, crlf):
    t = '\n'.join(lines)
    return t.replace('\n', '\r\n') if crlf else t


def write(path, text):
    """Write and read back from disk (this PC flipped bits in copies: STATUS, Hardware)."""
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='latin-1', newline='') as f: f.write(text); f.flush(); os.fsync(f.fileno())
    if open(path, encoding='latin-1', newline='').read() != text: raise SystemExit('READ-BACK DIFFERS: %s (written text is not what the disk holds)' % rel(path))


STR_RE = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'')


def nc(s):
    """The line without its trailing `//` comment (a `//` inside a string or char literal stays), right-stripped."""
    m = STR_RE.sub(lambda g: 'x' * len(g.group(0)), s); i = m.find('//')
    return (s if i < 0 else s[:i]).rstrip()


def block_end(lines, i):
    """lines[i] is a `// 0xADDR` line. -> index of the function's closing line when a function follows it (further comment lines, the
    signature, a `{` line, the first column-0 `}`), else None (a head comment that starts with an address, a "moved to" line, data)."""
    j = i + 1
    while j < len(lines) and lines[j].startswith('//') and not ADDR_RE.match(lines[j]): j += 1
    if j >= len(lines) or not lines[j].strip() or lines[j][0] in '/#}{ \t': return None
    if '{' in lines[j] and nc(lines[j]).endswith('}'): return j                           # a one-line function
    k = j
    while k < len(lines) and nc(lines[k]) != '{':                         # 2026-12-06: a trailing `//` comment on the signature or the `{` line is no reason to refuse
        if not lines[k].strip() or lines[k].startswith('//') or nc(lines[k]).endswith(';'): return None
        k += 1
    while k < len(lines) and nc(lines[k]) != '}':
        if ADDR_RE.match(lines[k]): return None
        k += 1
    return k if k < len(lines) else None


def blocks(lines):
    """-> [(address, first line, last line)] of every function block, in file order."""
    out = []
    for i, l in enumerate(lines):
        m = ADDR_RE.match(l)
        if m:
            k = block_end(lines, i)
            if k is not None: out.append((int(m.group(1), 16), i, k))
    return out


def func_name(blk):
    for l in blk[1:]:
        if l.startswith('//'): continue
        m = re.search(r'(operator\s*[^\s\w(]+|[~\w]+)\s*\(', l)
        return m.group(1) if m else '?'
    return '?'


def sig_block(dl, addr, sig):
    """2026-12-06 (--sig): a draft without `// 0xADDR` lines. The unique column-0 line that contains SIG and is followed by a function body gets
    a `// 0xADDR Qualified::name` line above it. -> new draft lines (the original plus that one line), the line index of the signature."""
    hits = []
    for j, l in enumerate(dl):
        if sig in l and l.strip() and l[0] not in '/#}{ \t' and block_end(dl[:j] + ['// 0x0'] + dl[j:], j) is not None: hits.append(j)
    if len(hits) != 1:
        raise Refused('--sig %r: %d function signatures in the draft%s' % (sig, len(hits), (' (lines %s)' % ', '.join(str(h + 1) for h in hits[:8])) if hits else
                      ' (wanted: a column-0 line containing it, followed by the body up to a column-0 `}`)'))
    j = hits[0]; m = re.search(r'((?:operator\s*[^\s\w(]+|[~\w]+)(?:::(?:operator\s*[^\s\w(]+|[~\w]+))*)\s*\(', nc(dl[j]))
    return dl[:j] + ['// %#x %s' % (addr, m.group(1) if m else '?')] + dl[j:], j


def ns_at(lines, i):
    """Names of the namespaces (`namespace X` + `{`) that are open at line I, by counting braces above it."""
    stack = []; pend = None
    for l in lines[:i]:
        t = nc(re.sub(r'/\*.*?\*/', '', STR_RE.sub('""', l)))
        m = re.match(r'\s*namespace\s+(\w+)\s*(\{)?', t)
        if m: pend = m.group(1)
        for ch in t:
            if ch == '{': stack.append(pend); pend = None
            elif ch == '}' and stack: stack.pop()
        if pend and t.strip() and not t.strip().startswith('namespace'): pend = None
    return [x for x in stack if x]


def find_decl(dl, name):
    """2026-12-06 (--carry): the top-level declaration of NAME in the draft: struct/class/union/enum definition, typedef, extern line,
    static/inline function. -> (lines with the comment lines right above, namespaces open there, first line index). Refused when none or several."""
    w = re.escape(name); hits = []
    for i, l in enumerate(dl):
        if not l.strip() or l[0] in '/#}{ \t': continue
        t = nc(l); kind = None
        if re.match(r'(?:typedef\s+)?(?:struct|class|union|enum)\s+%s\b' % w, t) or (t.startswith('typedef') and re.search(r'\b%s\s*;$' % w, t)): kind = 'type'
        elif re.match(r'extern\b', t) and re.search(r'\b%s\b' % w, t): kind = 'extern'
        elif re.match(r'(?:static\s+)?inline\b|static\b', t) and re.search(r'\b%s\s*\(' % w, t): kind = 'func'
        if not kind: continue
        k = i; brace = False
        if kind == 'func' and '{' in t and t.endswith('}'): pass                       # a one-line function
        elif kind == 'func':
            k = i + 1
            while k < len(dl) and not dl[k].startswith('}'): k += 1
        else:                                                          # type, extern: to the first `;` (a type with a body: the column-0 `}...;` that closes it)
            while k < len(dl):
                brace = brace or '{' in nc(dl[k])
                if (brace and k > i and dl[k].startswith('}') and nc(dl[k]).endswith(';')) or (brace and k == i and nc(dl[k]).endswith(';')) \
                        or (not brace and nc(dl[k]).endswith(';')): break
                k += 1
        if k >= len(dl): continue
        hits.append((i, k, kind == 'type' and not brace))
    full = [h for h in hits if not h[2]] or hits                       # a forward declaration `struct X;` only when there is no definition
    if len(full) != 1:
        raise Refused('--carry %s: %d top-level declarations in the draft%s' % (name, len(full), (' (lines %s)' % ', '.join(str(h[0] + 1) for h in full[:8])) if full else ''))
    i, k, _ = full[0]; a = i
    while a > 0 and dl[a - 1].startswith('//') and not ADDR_RE.match(dl[a - 1]): a -= 1
    return dl[a:k + 1], ns_at(dl, i), i


def add_lines(pl, extra, before):
    """Put each line of EXTRA after the last #include above line BEFORE, unless the part has it (same include target, or the same line)."""
    added = []
    for x in extra:
        m = INC_RE.match(x)
        have = any((m and (n := INC_RE.match(l)) and n.group(1).lower() == m.group(1).lower()) or l.strip() == x.strip() for l in pl)
        if have: continue
        inc = [i for i in range(before) if INC_RE.match(pl[i])]
        at = inc[-1] + 1 if inc else next((i for i in range(before) if not pl[i].startswith('//')), before)
        pl.insert(at, x); before += 1; added.append(x)
    return added


def plan(dl, pl, addr, draftname, partname, date, note, extra, sig=None, carry=()):
    """Draft lines, part lines (None: a new part) -> (new draft lines, new part lines, function name, block, added lines).
    SIG: the signature text that names the block when the draft has no `// 0xADDR` line; CARRY: names of declarations to copy along."""
    cand = [b for b in blocks(dl) if b[0] == addr]
    if not cand and sig: dl = sig_block(dl, addr, sig)[0]; cand = [b for b in blocks(dl) if b[0] == addr]
    if len(cand) != 1:
        moved = [l for l in dl if ADDR_RE.match(l) and int(ADDR_RE.match(l).group(1), 16) == addr and ' moved to ' in l]
        raise Refused('%d function blocks at %#x in %s%s' % (len(cand), addr, draftname, ' (already moved: `%s`)' % moved[0][:110] if moved else
                      ' (wanted: a column-0 line `// %#x ...`, the signature, `{` ... a column-0 `}`)' % addr))
    _, i, k = cand[0]; blk = dl[i:k + 1]; name = func_name(blk)
    line = '// %#x %s: exact since %s%s, moved to %s' % (addr, name, date, ' (%s)' % note if note else '', partname)
    nd = dl[:i] + [line] + dl[k + 1:]
    gl = []; nsc = []; nsn = ns_at(dl, i)                      # carried declarations: global ones go after the includes, namespace ones before the block
    for c in carry:
        d, dns, _ = find_decl(dl, c)
        if dns != nsn[:len(dns)] and dns: raise Refused('--carry %s lives in namespace %s, the block in %s: by hand' % (c, '::'.join(dns), '::'.join(nsn) or 'none'))
        (nsc if dns else gl).append((c, d))
    if pl is None:
        seen = set(); incs = []
        for l in dl[:i]:
            m = INC_RE.match(l)
            if m and m.group(1).lower() not in seen: seen.add(m.group(1).lower()); incs.append(l)
        np_ = ['// Reconstruction (Starsiege-only; a partial file cut from %s, retail 1.000 %#x-%#x; every name is a GUESS). Its one function is exact' % (draftname, addr, addr),
               '// (scripts/part_move.py, %s%s). Bounds and evidence of the whole file: %s.' % (date, ': ' + note if note else '', draftname)] + incs + ['']
        added = add_lines(np_, extra, len(np_) - 1)
        for c, d in gl: np_ += d + ['']; added.append('carry ' + c)
        body = [x for c, d in nsc for x in d + ['']] + blk; added += ['carry ' + c for c, d in nsc]
        if nsn:
            body = [x for n in nsn for x in ['namespace ' + n, '{', '']] + body + [''] + ['} // namespace ' + n for n in reversed(nsn)]
        return nd, np_ + body + [''], name, blk, added
    pb = blocks(pl)
    if any(a == addr for a, _, _ in pb): raise Refused('%s already holds a block at %#x (delete the draft\'s copy by hand)' % (partname, addr))
    np_ = list(pl)
    added = add_lines(np_, extra, pb[0][1] if pb else len(np_)); sh = len(added)
    for c, d in gl:                                                    # once: not when the part has the declaration's first code line
        first = next(x for x in d if not x.startswith('//'))
        if any(x.strip() == first.strip() for x in np_): continue
        inc = [j for j in range(pb[0][1] if pb else len(np_)) if INC_RE.match(np_[j])]
        at = inc[-1] + 1 if inc else 0; ins = [''] + d + ['']
        np_[at:at] = ins; sh += len(ins); added.append('carry ' + c)
    nblk = [x for c, d in nsc if not any(y.strip() == next(z for z in d if not z.startswith('//')).strip() for y in np_) for x in d + ['']] + blk
    added += ['carry ' + c for c, d in nsc]
    later = [b for b in pb if b[0] > addr]
    if later:
        at = later[0][1] + sh; np_[at:at] = nblk + ['']
    else:
        while np_ and not np_[-1].strip(): np_.pop()
        # 186th: a part that closes a namespace after its last function (`};` or `}` at column 0) gets the block before that line
        last = pb[-1][2] + sh if pb else -1
        close = [j for j in range(last + 1, len(np_)) if re.match(r'^\}\s*;?\s*(//.*)?$', np_[j])]
        if pb and close:
            at = close[0]
            while at > last + 1 and not np_[at - 1].strip(): at -= 1
            np_[at:at] = [''] + nblk
        else:
            np_ += [''] + nblk + ['']
    return nd, np_, name, blk, added


def swaps_find(sl, srcrel):
    """-> (index, fields) of the active line of SRC in the swaps list, or (None, None)."""
    for k, l in enumerate(sl):
        f = l.split('#')[0].split()
        if len(f) >= 2 and f[0] == srcrel and re.fullmatch(r'[0-9a-fA-F]+', f[1]): return k, f
    return None, None


def swaps_plan(sl, partrel, draftrel, addr, data):
    """-> (new list lines, index of the part's line, new line, old line or None, text address, the fields after it)."""
    k, f = swaps_find(sl, partrel)
    if k is not None:
        t = min(int(f[1], 16), addr); ex = f[2:]
        if data:
            ex = [x for x in ex if '=' in x]; ex.insert(0, data)
        new = re.sub(r'^(\S+\s+)[0-9a-fA-F]+', lambda m: m.group(1) + '%x' % t, sl[k]) if t != int(f[1], 16) else sl[k]
        if data: new = '%s %x %s' % (partrel, t, ' '.join(ex))
        return sl[:k] + [new] + sl[k + 1:], k, new, sl[k], t, ex
    if any(partrel in l for l in sl): raise Refused('%s is named in %s but has no active line (parked?): unpark it or pick another part' % (partrel, rel(SWAPS)))
    # a new line: after the last active line of the same source family (FILE.cpp, FILE_pN.cpp in the same folder) below ADDR, else at the end
    fam = os.path.dirname(partrel) + '/' + re.sub(r'_p\w*$', '', os.path.basename(draftrel).rsplit('.', 1)[0])
    at = None
    for j, l in enumerate(sl):
        g = l.split('#')[0].split()
        if len(g) >= 2 and re.fullmatch(r'[0-9a-fA-F]+', g[1]) and re.fullmatch(re.escape(fam) + r'(_p\w*)?\.\w+', g[0]) and int(g[1], 16) < addr: at = j + 1
    if at is None: at = len(sl) - 1 if sl and sl[-1] == '' else len(sl)
    ex = [data] if data else []
    new = '%s %x%s' % (partrel, addr, ''.join(' ' + x for x in ex))
    return sl[:at] + [new] + sl[at:], at, new, None, addr, ex


def missing_names(text):
    """Identifiers the compiler's error lines name as undefined / not a member / not a type, in order, once each."""
    out = []
    for l in text.splitlines():
        if 'Error' in l and re.search(r'Undefined symbol|Undefined structure|not a member|Type name expected', l):
            out += [x for x in re.findall(r"'([~\w:]+)'", l) if x not in out]
    return out


def locked():
    try: pid = int(open(LOCK).read().split()[0]); os.kill(pid, 0); return pid
    except Exception: return 0


def udiff(a, b, name):
    return [l.rstrip('\n')[:200] for l in difflib.unified_diff(a, b, name, name + ' (new)', n=1, lineterm='')][2:]


def main(argv):
    argv = list(argv); opt = {'--note': '', '--sig': '', '--data': '', '--date': datetime.date.today().isoformat()}; extra = []; carry = []; dry = False; pos = []
    while argv:
        a = argv.pop(0)
        if a == '-n': dry = True
        elif a == '--include' and argv: extra.append(argv.pop(0))
        elif a == '--carry' and argv: carry.append(argv.pop(0))
        elif a in opt and argv: opt[a] = argv.pop(0)
        elif a.startswith('-'): sys.exit(__doc__.split('\nWhat it does')[0])
        else: pos.append(a)
    if len(pos) != 3 or not re.fullmatch(r'(0x)?[0-9a-fA-F]{5,8}', pos[1]): sys.exit(__doc__.split('\nWhat it does')[0])
    draft = os.path.abspath(pos[0]); addr = int(pos[1], 16)
    part = os.path.abspath(pos[2] if '/' in pos[2] else os.path.join(os.path.dirname(draft), pos[2]))
    say = print
    try:
        pid = locked()
        if pid: raise Refused('tools/check_state is running (PID %d): the relink reads the swapped files; run again when it is done' % pid)
        for p in (draft, part):
            if os.path.basename(os.path.dirname(p)).lower() != 'code': raise Refused('%s is not in a folder named `code`' % rel(p))
        if not os.path.exists(draft): raise Refused('no such draft: ' + rel(draft))
        if draft == part: raise Refused('DRAFT and PART are the same file')
        sl, scrlf = read(SWAPS)
        if swaps_find(sl, rel(draft))[0] is not None: raise Refused('%s is itself a swapped file (line %d of %s): moving a function out of it changes two swaps; by hand' % (rel(draft), swaps_find(sl, rel(draft))[0] + 1, rel(SWAPS)))
        dl, dcrlf = read(draft); isnew = not os.path.exists(part)
        pl, pcrlf = (None, dcrlf) if isnew else read(part)
        nd, np_, name, blk, added = plan(dl, pl, addr, os.path.basename(draft), os.path.basename(part), opt['--date'], opt['--note'], extra, opt['--sig'] or None, carry)
        nsl, k, newline, oldline, T, ex = swaps_plan(sl, rel(part), rel(draft), addr, opt['--data'].lower().replace('0x', ''))
    except Refused as e:
        say('PART_MOVE REFUSED: %s' % e); return 2
    # ---- the test copy and its preflight ------------------------------------------------------------------------------------
    stem = os.path.basename(part).rsplit('.', 1)[0]; tdir = os.path.join(TEST, stem)
    copy = os.path.join(tdir, 'code', os.path.basename(part)); tlist = os.path.join(tdir, 'swaps.txt')
    write(copy, text_of(np_, pcrlf))
    # 185th (WORK_PACKAGES 4a, 183rd): a part's private header sits beside it (`#include "code/X.h"`, resolved from recon/<lib>); the test copy's
    # library folder is tdir, so the headers of the part's own code folder are copied into tdir/code (35 files, 576 KB in recon/program).
    for h in glob.glob(os.path.join(os.path.dirname(os.path.abspath(part)), '*.h')):
        shutil.copy2(h, os.path.join(tdir, 'code', os.path.basename(h)))
    tl = list(nsl); tl[k] = '%s %x%s' % (rel(copy), T, ''.join(' ' + x for x in ex)); write(tlist, text_of(tl, scrlf))
    p = subprocess.run([sys.executable, '-I', 'scripts/swap_preflight.py', rel(copy), '%x' % T] + ex, cwd=ROOT, env=dict(os.environ, SS_SWAPS=tlist),
                       capture_output=True, text=True, timeout=900)
    out = (p.stdout + p.stderr).replace(rel(copy), rel(part) + ' (test copy)').splitlines()
    head = '%#x %s: %s -> %s%s (%d lines)' % (addr, name, rel(draft), rel(part), ' (NEW part)' if isnew else '', len(blk))
    if p.returncode != 0 or not out or not out[0].startswith('PREFLIGHT PASS'):
        say('PART_MOVE FAIL   %s: nothing written' % head)
        for l in out[:40]: say('  ' + l[:230])
        miss = missing_names('\n'.join(out))
        for n in sorted({int(x) for x in re.findall(r'Error \S+ (\d+):', '\n'.join(out))}):      # also the names on the lines the compiler objects to that the draft declares
            for tk in re.findall(r'[~\w]+', np_[n - 1] if 0 < n <= len(np_) else ''):
                if tk in miss: continue
                try: find_decl(np_, tk); continue                      # the part has it already
                except Refused: pass
                try: find_decl(dl, tk); miss.append(tk)
                except Refused: pass
        if miss:                                                       # 2026-12-06: the identifiers the compiler names, and which of them the draft declares
            say('  missing identifiers named by the compiler: ' + ', '.join(miss))
            for x in miss:
                try: say('    %s: declared in the draft (line %d): pass --carry %s' % (x, find_decl(dl, x)[2] + 1, x))
                except Refused: say('    %s: no top-level declaration in the draft: pass --include LINE' % x)
        say('  test copy: %s (list: %s)' % (rel(copy), rel(tlist)))
        return 1
    # ---- PASS: the head range, then the three writes ------------------------------------------------------------------------
    m = PLACE_RE.search('\n'.join(out)); rnote = 'part head: no `retail 1.000 0xA-0xB` range found, left as it is'
    for i, l in enumerate(np_):
        if not l.startswith('//'): break
        r = RANGE_RE.search(l)
        if not r: continue
        old = (int(r.group(2), 16), int(r.group(3), 16))
        if not m: rnote = 'part head: range %#x-%#x left (the preflight printed no placed text range)' % old
        elif isnew or oldline is None or old[0] == int(oldline.split('#')[0].split()[1], 16):
            lo, hi = int(m.group(1), 16), int(m.group(2), 16)
            tail = l[r.end():]; g = LIST_RE.match(tail); lst = ''
            if g and not isnew:                                        # 2026-12-06: the name goes in at its address among the listed names that are blocks of the part
                names = g.group(2).split(', '); at = len(names)
                pa = {func_name(np_[b[1]:b[2] + 1]): b[0] for b in blocks(np_)}
                for n, nm in enumerate(names):
                    if pa.get(nm.split('::')[-1], 0) > addr: at = n; break
                names.insert(at, '%s since %s' % (name, opt['--date']))
                tail = g.group(1) + ', '.join(names) + ')' + tail[g.end():]; lst = '; its name list got `%s since %s` (position %d of %d)' % (name, opt['--date'], at + 1, len(names))
            np_[i] = l[:r.start()] + '%s%#x-%#x' % (r.group(1), lo, hi) + tail
            rnote = 'part head: retail 1.000 %#x-%#x -> %#x-%#x (the placed text range)%s' % (old + (lo, hi, lst)) if not isnew else 'part head: retail 1.000 %#x-%#x' % (lo, hi)
            if not isnew and not lst: rnote += '; its TEXT is not rewritten: add %s by hand if the head lists the functions' % name
        else: rnote = 'part head: range %#x-%#x is not the part\'s old start %s, left as it is (correct it by hand)' % (old + (oldline.split()[1],))
        break
    say('PART_MOVE %s   %s' % ('PASS (dry run, nothing written)' if dry else 'PASS', head))
    say('  ' + rnote)
    if added: say('  lines added to the part: ' + ' | '.join(x.strip()[:70] for x in added))
    if oldline is None: say('  swaps: NEW line %d: %s' % (k + 1, newline))
    elif oldline != newline: say('  swaps: line %d: %s -> %s' % (k + 1, ' '.join(oldline.split()), ' '.join(newline.split())))
    else: say('  swaps: line %d unchanged: %s' % (k + 1, ' '.join(newline.split())))
    for l in out[:1] + [l for l in out[1:] if re.match(r'[1-4] \w', l) or l.startswith('time:')]: say('  ' + l[:230])
    if dry:
        for l in udiff(dl, nd, os.path.basename(draft))[:12] + udiff(pl or [], np_, os.path.basename(part))[:60]: say('  | ' + l)
        return 0
    pid = locked()
    if pid: say('  NOT WRITTEN: tools/check_state started meanwhile (PID %d); run again when it is done' % pid); return 2
    try:
        if read(draft)[0] != dl or (not isnew and read(part)[0] != pl) or read(SWAPS)[0] != sl:
            say('  NOT WRITTEN: the draft, the part or the swaps list changed while the preflight ran; run again'); return 2
    except Refused as e:
        say('  NOT WRITTEN: %s' % e); return 2
    write(part, text_of(np_, pcrlf)); write(draft, text_of(nd, dcrlf))
    if nsl != sl: write(SWAPS, text_of(nsl, scrlf))
    say('  written and read back: %s, %s%s' % (rel(part), rel(draft), ', ' + rel(SWAPS) if nsl != sl else ''))
    say('  next: python3 -I scripts/commit_both.py --check -m MSG -t LINE   (tools/check_state --full is the proof)')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
