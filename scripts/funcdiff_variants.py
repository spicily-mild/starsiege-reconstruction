"""Like try_variants.py, but scores each variant with funcdiff.py (works for UNPLACED functions, whose port_file row shows nothing).

usage (repo root): .venv/bin/python -I scripts/funcdiff_variants.py NAME FILE VARIANTS SYMBOL RETAIL_ADDR RETAIL_SIZE
  NAME, FILE, VARIANTS as for try_variants.py (one file only: `@@ old` block first, then `@@ label` blocks).
  Prints one line per variant: compiled size, instruction count, similarity, and the first diff line (or "identical ...").
  FDS=1 in the environment: compare with funcdiff -S (ignore stack slots and registers). FILE is restored at the end."""
import sys, subprocess, os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/')
if len(sys.argv) < 7: sys.exit(__doc__)
name, path, vf, sym, addr, size = sys.argv[1:7]
txt=open(vf).read().split('\n')
blocks=[]; cur=None
for l in txt:
    if l.startswith('@@ '):
        cur=[l[3:].strip(), []]; blocks.append(cur)
    elif cur is not None: cur[1].append(l)
blocks=[(k,'\n'.join(v).rstrip('\n')) for k,v in blocks]
orig=open(os.path.join(ROOT,path)).read(); old=blocks[0][1]
assert orig.count(old)==1, 'old snippet must occur once'
try:
    for k,v in blocks:
        open(os.path.join(ROOT,path),'w').write(orig.replace(old,v))
        subprocess.run([ROOT+'/.venv/bin/python','-I',ROOT+'/scripts/port_file.py',name],capture_output=True,cwd=ROOT)
        r=subprocess.run([ROOT+'/.venv/bin/python','-I',ROOT+'/scripts/funcdiff.py','%s/%s.obj'%(M4R,name),sym,addr,size]+(['-S'] if os.environ.get('FDS') else []),capture_output=True,text=True,cwd=ROOT).stdout.split('\n')
        print('%-10s %s'%(k, r[0][r[0].find('compiled'):]), '|', r[1] if len(r)>1 else '')
finally:
    open(os.path.join(ROOT,path),'w').write(orig)
    subprocess.run([ROOT+'/.venv/bin/python','-I',ROOT+'/scripts/port_file.py',name],capture_output=True,cwd=ROOT)
