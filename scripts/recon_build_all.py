"""Compile every file listed in tools/swaps.txt for tools/check_state: in parallel, and only the files whose inputs changed.

usage: .venv/bin/python scripts/recon_build_all.py [SWAPS=tools/swaps.txt] [-j N=4] [--force]
  Objects go to work/m4/<name>.obj as with recon_build.py (same flags: calibrate.BASE, same compile_at).
  work/m4/<name>.key = sha256 over: the source, every file under recon/include, tools/shim_inc and work/gen_inc, scripts/calibrate.py,
  followed by the sha256 of the object that compile produced. A file is skipped only when its key is unchanged AND the object on disk
  is still that object (port_file.py, try_variants.py and recon_build.py write objects there too, without a key).
  Headers of tribes/ are not in the key: that tree is pinned to one commit (tools/check_target checks it).
  Prints one `COMPILE FAILED: <src>` line per failure (check_state appends them to work/m4/failures) and a summary on stderr."""
import concurrent.futures, hashlib, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c

def sha(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()

def shared_key():
    h = hashlib.sha256()
    files = [ROOT + '/scripts/calibrate.py']
    for top in ('recon/include', 'tools/shim_inc', 'work/gen_inc'):
        for dp, dn, fn in os.walk(ROOT + '/' + top):
            dn.sort(); files += [os.path.join(dp, f) for f in sorted(fn)]
    for f in files:
        h.update(os.path.relpath(f, ROOT).encode() + b'\0' + sha(f).encode() + b'\n')
    h.update(c.BASE.encode())
    return h.hexdigest()

def main():
    a = sys.argv[1:]
    jobs = int(a[a.index('-j') + 1]) if '-j' in a else 4
    pos = [x for i, x in enumerate(a) if not x.startswith('-') and (i == 0 or a[i - 1] != '-j')]
    swaps = pos[0] if pos else ROOT + '/tools/swaps.txt'
    out = M4; os.makedirs(out, exist_ok=True)
    srcs = []
    for l in open(swaps):
        f = l.split()
        if not f or l.startswith('#') or f[0].lower().endswith('.asm'): continue   # .asm: assembled by tools/check_state (TASM)
        p = os.path.join(ROOT, f[0])
        if os.path.isfile(p) and p not in srcs: srcs.append(p)
    shared = shared_key()
    todo, skipped = [], 0
    for s in srcs:
        n = os.path.basename(s).rsplit('.', 1)[0]
        obj, keyf = '%s/%s.obj' % (out, n), '%s/%s.key' % (out, n)
        want = hashlib.sha256((shared + sha(s)).encode()).hexdigest()
        have = open(keyf).read().split() if os.path.exists(keyf) else []
        if '--force' not in a and len(have) == 2 and have[0] == want and os.path.exists(obj) and sha(obj) == have[1]: skipped += 1
        else: todo.append((s, obj, keyf, want))
    def build(t):
        s, obj, keyf, want = t
        if os.path.exists(keyf): os.remove(keyf)
        ok = c.compile_at(s, out, c.BASE)
        if ok: open(keyf, 'w').write('%s %s\n' % (want, sha(obj)))
        return s, bool(ok)
    failed = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as ex:
        for s, ok in ex.map(build, todo):
            if not ok: failed.append(s)
    for s in srcs:                                   # report in list order
        if s in failed: print('COMPILE FAILED: %s' % os.path.relpath(s, ROOT))
    sys.stderr.write('recon_build_all: %d files, %d compiled (%d failed), %d unchanged\n' % (len(srcs), len(todo), len(failed), skipped))

main()
