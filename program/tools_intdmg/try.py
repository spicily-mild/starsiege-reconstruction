# usage: try.py FILE VARIANTS ROWREGEX : same block format as try_variants.py, but runs port_file directly (no lock)
import sys,re,subprocess
f,v,rx=sys.argv[1:4]
orig=open(f).read()
blocks=re.split(r'^@@ ?(.*)\n',open(v).read(),flags=re.M)[1:]
items=list(zip(blocks[0::2],blocks[1::2]))
old=items[0][1]
assert orig.count(old)==1,'old not unique'
try:
  for lab,txt in items:
    open(f,'w').write(orig.replace(old,txt))
    out=subprocess.run(['python3','-I','scripts/port_file.py',f],capture_output=True,text=True).stdout
    rows=[l[:230] for l in out.splitlines() if re.search(rx,l) or 'error' in l.lower()]
    print('##',lab); print('\n'.join(rows) or '(row not listed: exact?)')
finally: open(f,'w').write(orig)
