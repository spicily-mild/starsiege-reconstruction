"""Which files of CD images are not yet held here (data/holdings_index.csv, data/builds, the exchange picks)? Standard library only.
usage: python3 -I scripts/probes/image_new_files.py OUT.tsv IMAGE...   (raw .bin or .iso; read in place with scripts/iso_bin.py)
Writes one row per file of each image: image, path, size, sha256, held (holdings|builds|picks|no), odd_name (1 when the name had
UCS-2 or unprintable bytes, i.e. iso_bin.py before A-011 failed on it). Prints a count per image and the not-held programs.
Made 2026-11-24 for R-050 after the A-011 reader fix; gate: the Sep 18 1998 image's RBSTARSI.EXE is found as held (= builds/
Starsiege_0183_19980918.exe, as the archive says). Future uses: any new disc image, before asking for picks."""
import sys, os, csv, hashlib
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import iso_bin
held = {}
for r in csv.DictReader(open('data/holdings_index.csv')): held[r['sha256']] = 'holdings'
for d in ('data/builds',):
    for root, _, fs in os.walk(d):
        for f in fs: held.setdefault(hashlib.sha256(open(os.path.join(root, f), 'rb').read()).hexdigest(), 'builds')
P = '/mnt/c/starsiege_exchange/from_archive/picks'
for root, _, fs in os.walk(P):
    for f in fs: held.setdefault(hashlib.sha256(open(os.path.join(root, f), 'rb').read()).hexdigest(), 'picks')
w = csv.writer(open(sys.argv[1], 'w', newline=''), delimiter='\t')
w.writerow(['image', 'path', 'size', 'sha256', 'held', 'odd_name'])
for im in sys.argv[2:]:
    img = iso_bin.Image(im); n = {}; odd_seen = set()
    orig = iso_bin.decode_name
    def spy(raw):
        name = orig(raw)
        if not any(raw[0::2]) and len(raw) >= 2 or any(b < 32 for b in raw if b not in (0, 1)): odd_seen.add(name)
        return name
    iso_bin.decode_name = spy
    for p, l, z in img.walk():
        h = hashlib.sha256(img.read(l, z)).hexdigest(); k = held.get(h, 'no')
        odd = int(os.path.basename(p) in odd_seen)
        w.writerow([os.path.basename(im), p, z, h, k, odd]); n[k] = n.get(k, 0) + 1
        if k == 'no' and p.lower().endswith(('.exe', '.dll', '.pdb', '.map', '.tds', '.lib', '.obj')): print('  not held:', z, p)
    iso_bin.decode_name = orig
    print(os.path.basename(im), n)
