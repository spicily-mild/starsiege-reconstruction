"""Which functions of a compiled object use strings that the retail 1.000 exe does not contain (a function, command or message that
was added after 1.000, or a 1999 text that differs).

usage: .venv/bin/python -I scripts/absent_check.py OBJ [--all] [--exe PATH]
  OBJ    a compiled object (work/m4/NAME.obj after port_file.py)
  --all  also list functions whose strings are all present
  --exe  another build to search (default data/builds/Starsiege_1000_retail.exe); e.g. the 1.004 exe to see when a text appeared

Per function: every string literal it references (fixups from _TEXT into the object's _DATA), each marked `+` (in the exe) or
`-` (not in the exe, searched as the NUL-terminated text). Verdict column:
  ABSENT?   it has strings and none of them is in the exe: likely not in the 1999 file (check with find_in_retail.py; remove it
            from the recon copy with a `// retail 1.000:` comment and a differences_1999.csv row)
  CHANGED?  some strings missing: a 1999 text differs (read retail's nearby strings with retdata.py --strings) or a line was added
  ok        all present
Short strings (under 4 characters) are listed but do not count: "%d" occurs everywhere.

Found with the hand-made version of this (thirteenth session, 2026-11-19): about 30 functions and console commands absent in
1.000 in simTed, LSMapper, tedPlugin, LSPlugin (Tribes' "new methods"/commands), the "LS::" command names (1999: "LSCreate"...)."""
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, obj_externs

def cstr(data, off):
    end = data.find(b'\0', off)
    return bytes(data[off:end if end >= 0 else len(data)])

def main():
    args = sys.argv[1:]
    if not args: sys.exit(__doc__)
    show_all = '--all' in args; args = [a for a in args if a != '--all']
    exe_path = c.EXE
    if '--exe' in args: k = args.index('--exe'); exe_path = args[k + 1]; del args[k:k + 2]
    obj = args[0]
    exe = open(exe_path, 'rb').read()
    pubs, segs, fix, names = c.parse_omf(obj)
    data_idx = [i for i, n in names.items() if n == '_DATA']
    data = bytes(segs[data_idx[0]]) if data_idx else b''
    text_idx = [i for i, n in names.items() if n == '_TEXT']
    funcs = sorted((o, n) for n, (s, o) in pubs.items() if text_idx and s == text_idx[0])
    def owner(off):
        nm = None
        for o, n in funcs:
            if o <= off: nm = n
            else: break
        return nm
    per = {}
    for seg, off, rel, kind, tgt, add in obj_externs.fixups(obj):
        if seg != '_TEXT' or tgt != '_DATA' or rel: continue
        s = cstr(data, add)
        if not s or not all(32 <= b < 127 or b in (9, 10, 13) for b in s): continue
        f = owner(off)
        if f: per.setdefault(f, []).append(s)
    for o, f in funcs:
        strs = list(dict.fromkeys(per.get(f, [])))
        if not strs and not show_all: continue
        marks = [(s, (b'\0' + s + b'\0') in exe or exe.startswith(s + b'\0')) for s in strs]
        counted = [m for s, m in marks if len(s) >= 4]
        verdict = 'ok' if all(counted) else ('ABSENT?' if counted and not any(counted) else 'CHANGED?')
        if verdict == 'ok' and not show_all: continue
        print('%-9s %s' % (verdict, f))
        for s, m in marks:
            print('            %s %s' % ('+' if m else '-', s.decode('latin-1')[:100]))

if __name__ == '__main__':
    main()
