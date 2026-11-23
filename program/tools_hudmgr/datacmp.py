# usage: datacmp.py OBJ RETAIL_ADDR  -> compare the object's _DATA with retail bytes (relocated dwords may differ), print first differences
import sys, struct
sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/scripts')
import obj_data
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
exe = open(ROOT + '/data/builds/Starsiege_1000_retail.exe', 'rb').read()
pe = struct.unpack_from('<I', exe, 0x3c)[0]; nsec = struct.unpack_from('<H', exe, pe + 6)[0]; opt = struct.unpack_from('<H', exe, pe + 20)[0]
base = struct.unpack_from('<I', exe, pe + 24 + 28)[0]
secs = []
for i in range(nsec):
    o = pe + 24 + opt + i * 40
    vs, va, rs, ro = struct.unpack_from('<IIII', exe, o + 8); secs.append((va, vs, ro, rs))
def rd(a, n):
    r = a - base
    for va, vs, ro, rs in secs:
        if va <= r < va + max(vs, rs): return exe[ro + r - va: ro + r - va + n]
res = obj_data.segment_bytes(sys.argv[1], '_DATA') if hasattr(obj_data, 'segment_bytes') else None
n, b = res
r = rd(int(sys.argv[2], 16), len(b))
print('len', len(b), 'bytes differing', sum(1 for x, y in zip(b, r) if x != y))
ptr = set()
for k in range(18):
    for j in range(4): ptr.add(0x18 + 28 * k + j)
d = [i for i, (x, y) in enumerate(zip(b, r)) if x != y and i not in ptr]
print('after masking the table pointers:', len(d))
print('first diffs at', [hex(int(sys.argv[2], 16) + i) for i in d[:20]])
