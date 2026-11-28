"""outside_gate.py - the gate of the outside-run checker (outside/tools/check_run.py; docs/OUTSIDE_RUNS.md): run it on every run of a
built package and compare it, function by function, with this project's own tools on the same files.

usage (repo root): .venv/bin/python -I scripts/probes/outside_gate.py PKG_CLONE
  PKG_CLONE  a clone of the package (scripts/outside_package.py) whose tribes/ points at this repo's Tribes clone (a symlink is fine)
For each run with a recon file (stuck functions, EXAMPLE): check_run.py's verdict per function against port_file.py --all (SS_WORK=
work/outside_m4, so work/m4 is untouched), and the object's _TEXT and _DATA bytes against the pipeline's object (same compiler).
For a back-port: the Tribes file is copied into the clone's run folder (as a contributor does) and check_run's verdicts are set
against tu_report.py on the same Tribes file compiled by calibrate.compile_at (port_file needs a recon copy, which this probe does not
make), and its similarity against funcdiff.py at the address functions.json gives. Prints one table and a score line."""
import os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PY = ROOT + '/.venv/bin/python'; EXE = ROOT + '/data/builds/Starsiege_1000_retail.exe'
sys.path.insert(0, ROOT + '/scripts'); import calibrate as c
ROW = re.compile(r'^(\S+)\s+(\S+)\s+(\S*)\s+(\d+)\s+(\d+)\s+(EXACT|CALLS|DIFF|UNPLACED)\s+([\d.]+)')

def rows(text):
    out = []
    for l in text.splitlines():
        m = ROW.match(l)
        if m: out.append((m.group(1), m.group(2), m.group(6), float(m.group(7))))
    return out

def segs(obj):
    pubs, sg, fix, names = c.parse_omf(obj)
    return {n: bytes(sg[i]) for i, n in names.items() if n in ('_TEXT', '_DATA')}

def main():
    pkg = os.path.abspath(sys.argv[1]); env = dict(os.environ, SS_WORK='work/outside_m4')
    import csv
    runs = [r for r in csv.DictReader(open(ROOT + '/tables/outside_runs.csv')) if os.path.isdir(pkg + '/runs/' + r['id'])]
    total = agree = 0; lines = []
    for r in runs:
        rid = r['id']; rd = pkg + '/runs/' + rid
        if r['kind'] == 'backport':
            src = ROOT + '/tribes/' + r['tribes_file']; os.makedirs(rd + '/code', exist_ok=True)
            dst = rd + '/code/' + os.path.basename(src)
            if not os.path.exists(dst): shutil.copy2(src, dst)
        cr = subprocess.run([PY, '-I', pkg + '/tools/check_run.py', rid, '--exe', EXE], capture_output=True, text=True, cwd=pkg)
        ours = rows(cr.stdout)
        if r['kind'] == 'backport':
            bp = ROOT + '/work/outside_m4/gate_bp'; obj = c.compile_at(ROOT + '/tribes/' + r['tribes_file'], bp, c.BASE)
            ref = rows(subprocess.run([PY, ROOT + '/scripts/tu_report.py', bp, '--file', os.path.basename(src)[:-4]], capture_output=True,
                                      text=True, cwd=ROOT).stdout) if obj else []
            tool = 'tu_report (Tribes file)'
            if not obj and 'COMPILE FAILED' in cr.stdout:
                lines.append('%-8s compile fails in both (check_run: %s)' % (rid, cr.stdout.splitlines()[1][:90] if len(cr.stdout.splitlines()) > 1 else ''))
                total += 1; agree += 1; continue
        else:
            pf = subprocess.run([PY, ROOT + '/scripts/port_file.py', os.path.basename(r['recon_file'])[:-4], '--all'], capture_output=True,
                                text=True, cwd=ROOT, env=env)
            ref = rows(pf.stdout); tool = 'port_file --all'
            name = os.path.basename(r['recon_file'])[:-4]
            a = segs(pkg + '/build/obj/%s/%s.obj' % (rid, name)); b = segs(ROOT + '/work/outside_m4/%s.obj' % name)
            lines.append('%-8s object bytes: _TEXT %s, _DATA %s (package compile vs pipeline compile)' % (rid,
                         'equal' if a.get('_TEXT') == b.get('_TEXT') else 'DIFFER', 'equal' if a.get('_DATA') == b.get('_DATA') else 'DIFFER'))
        for k in range(max(len(ours), len(ref))):
            o = ours[k] if k < len(ours) else None; f = ref[k] if k < len(ref) else None
            same = o and f and o[0] == f[0] and o[2] == f[2] and (o[1] == f[1] or f[2] == 'UNPLACED')
            note = ''
            if o and f and o[2] != f[2] and f[2] == 'UNPLACED' and o[1] != '-':
                fd = subprocess.run([PY, ROOT + '/scripts/funcdiff.py', bp + '/' + os.path.basename(src)[:-4] + '.obj', o[0], o[1]],
                                    capture_output=True, text=True, cwd=ROOT).stdout.splitlines()
                note = ' (%s only placed by functions.json; funcdiff at %s: %s)' % (tool, o[1], re.search(r'similarity [\d.]+%', fd[0]).group(0) if fd else '?')
            total += 1; agree += bool(same)
            lines.append('%-8s %-50s check_run %-9s %-8s %5.1f | %s %-9s %-8s %5.1f  %s%s' % (rid, (o or f)[0][:50],
                         o[1] if o else '-', o[2] if o else '-', o[3] if o else 0, tool, f[1] if f else '-', f[2] if f else '-',
                         f[3] if f else 0, 'SAME' if same else 'DIFFERENT', note))
    print('\n'.join(lines))
    print('score: %d of %d verdicts the same' % (agree, total))

if __name__ == '__main__':
    main()
