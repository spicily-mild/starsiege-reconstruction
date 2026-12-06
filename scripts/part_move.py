#!/usr/bin/env python3
"""Move ONE exact function from a draft into a partial file, and change the file and its tools/swaps.txt line in the same call, only when `swap_preflight.py` passes (WORK_PACKAGES 4a, STATUS T1; skill starsiege-only step 2b).

usage (repo root):
  python3 -I scripts/part_move.py DRAFT 0xADDR PART [--note TEXT] [--include LINE]... [--data HEX] [--date YYYY-MM-DD] [-n]
DRAFT and PART are source files in a folder named `code` (recon/<library>/code/); PART without a folder is taken beside DRAFT; a PART
that does not exist is made (head comment, the draft's #include lines above the function, the function) and gets a new swaps line.
  --note TEXT      why it is exact now; goes into the draft's "moved to" line (and a new part's head)
  --include LINE   a line the part needs, verbatim (an #include with its comment, or an extern declaration); added after the part's
                   last #include unless the part already has it. Repeat for more lines.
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
part's head comment (which functions it holds) is not rewritten, only its range; declarations the function needs from the draft are
not carried along (the test compile fails and names them: pass each with --include); a PASS is the preflight's PASS, the proof is
`tools/check_state --full` (commit_both.py --check). SS_SWAPS / SS_WORK as swap_preflight.py.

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
TEST = os.path.join(ROOT, 'work/part_move')
LOCK = os.path.join(ROOT, 'work/.check_state.lock')
ADDR_RE = re.compile(r'// (0x[0-9a-fA-F]{5,8})\b')
RANGE_RE = re.compile(r'([Rr]etail (?:1\.000 )?)0x([0-9a-fA-F]+)-0x([0-9a-fA-F]+)')
LIST_RE = re.compile(r': ((?:[~\w:]+, )*[~\w:]+)\)')          # `0xA-0xB: name, name)`: the head lists the part's functions by name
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


def block_end(lines, i):
    """lines[i] is a `// 0xADDR` line. -> index of the function's closing line when a function follows it (further comment lines, the
    signature, a `{` line, the first column-0 `}`), else None (a head comment that starts with an address, a "moved to" line, data)."""
    j = i + 1
    while j < len(lines) and lines[j].startswith('//') and not ADDR_RE.match(lines[j]): j += 1
    if j >= len(lines) or not lines[j].strip() or lines[j][0] in '/#}{ \t': return None
    if '{' in lines[j] and lines[j].rstrip().endswith('}'): return j                      # a one-line function
    k = j
    while k < len(lines) and lines[k].rstrip() != '{':
        if not lines[k].strip() or lines[k].startswith('//') or lines[k].rstrip().endswith(';'): return None
        k += 1
    while k < len(lines) and lines[k].rstrip() != '}':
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


def plan(dl, pl, addr, draftname, partname, date, note, extra):
    """Draft lines, part lines (None: a new part) -> (new draft lines, new part lines, function name, block, added lines)."""
    cand = [b for b in blocks(dl) if b[0] == addr]
    if len(cand) != 1:
        moved = [l for l in dl if ADDR_RE.match(l) and int(ADDR_RE.match(l).group(1), 16) == addr and ' moved to ' in l]
        raise Refused('%d function blocks at %#x in %s%s' % (len(cand), addr, draftname, ' (already moved: `%s`)' % moved[0][:110] if moved else
                      ' (wanted: a column-0 line `// %#x ...`, the signature, `{` ... a column-0 `}`)' % addr))
    _, i, k = cand[0]; blk = dl[i:k + 1]; name = func_name(blk)
    line = '// %#x %s: exact since %s%s, moved to %s' % (addr, name, date, ' (%s)' % note if note else '', partname)
    nd = dl[:i] + [line] + dl[k + 1:]
    if pl is None:
        seen = set(); incs = []
        for l in dl[:i]:
            m = INC_RE.match(l)
            if m and m.group(1).lower() not in seen: seen.add(m.group(1).lower()); incs.append(l)
        np_ = ['// Reconstruction (Starsiege-only; a partial file cut from %s, retail 1.000 %#x-%#x; every name is a GUESS). Its one function is exact' % (draftname, addr, addr),
               '// (scripts/part_move.py, %s%s). Bounds and evidence of the whole file: %s.' % (date, ': ' + note if note else '', draftname)] + incs + ['']
        added = add_lines(np_, extra, len(np_) - 1)
        return nd, np_ + blk + [''], name, blk, added
    pb = blocks(pl)
    if any(a == addr for a, _, _ in pb): raise Refused('%s already holds a block at %#x (delete the draft\'s copy by hand)' % (partname, addr))
    np_ = list(pl)
    added = add_lines(np_, extra, pb[0][1] if pb else len(np_)); sh = len(added)
    later = [b for b in pb if b[0] > addr]
    if later:
        at = later[0][1] + sh; np_[at:at] = blk + ['']
    else:
        while np_ and not np_[-1].strip(): np_.pop()
        # 186th: a part that closes a namespace after its last function (`};` or `}` at column 0) gets the block before that line
        last = pb[-1][2] + sh if pb else -1
        close = [j for j in range(last + 1, len(np_)) if re.match(r'^\}\s*;?\s*(//.*)?$', np_[j])]
        if pb and close:
            at = close[0]
            while at > last + 1 and not np_[at - 1].strip(): at -= 1
            np_[at:at] = [''] + blk
        else:
            np_ += [''] + blk + ['']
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


def locked():
    try: pid = int(open(LOCK).read().split()[0]); os.kill(pid, 0); return pid
    except Exception: return 0


def udiff(a, b, name):
    return [l.rstrip('\n')[:200] for l in difflib.unified_diff(a, b, name, name + ' (new)', n=1, lineterm='')][2:]


def main(argv):
    argv = list(argv); opt = {'--note': '', '--data': '', '--date': datetime.date.today().isoformat()}; extra = []; dry = False; pos = []
    while argv:
        a = argv.pop(0)
        if a == '-n': dry = True
        elif a == '--include' and argv: extra.append(argv.pop(0))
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
        nd, np_, name, blk, added = plan(dl, pl, addr, os.path.basename(draft), os.path.basename(part), opt['--date'], opt['--note'], extra)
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
            if g and not isnew: tail = ': %s, %s since %s)' % (g.group(1), name, opt['--date']) + tail[g.end():]; lst = '; its name list got `, %s since %s`' % (name, opt['--date'])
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
