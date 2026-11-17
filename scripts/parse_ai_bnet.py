"""Parse Starsiege .ai files (extras/AI/*.ai): Bayesian-network-like 'BNET'/'BNOD' records.
Layout inferred from the files themselves (reconstruction, not original code):
  BNET u32 size, u32 ?, u32 nextId, u32 k, k*u32 (all zero in shipped files), u32 nodeCount
  BNOD u32 size, u32 0, u32 id, 4*u32 editor rect, u32 len+name\\0, u32 nParents, nParents*u32 ids,
       u32 nStates, nStates*(u32 len+name\\0, u32 stateId, u32 0), u32 nProbs, nProbs*f32
  each BNOD record is padded to an even size."""
import struct, sys, json
def parse(d):
    assert d[:4] == b'BNET'
    size, a, nextid, b = struct.unpack_from('<4I', d, 4)
    p = 0x14 + 4*b; (n,) = struct.unpack_from('<I', d, p); p += 4
    hdr = dict(size=size, field8=a, nextId=nextid, field10=b, nodes=n)
    nodes = []
    while p < len(d) and d[p:p+4] == b'BNOD':
        (sz,) = struct.unpack_from('<I', d, p+4); start = p + 8; q = start + 4
        nid, *rect = struct.unpack_from('<5I', d, q); q += 20
        def s():
            nonlocal q
            (L,) = struct.unpack_from('<I', d, q); t = d[q+4:q+4+L].rstrip(b'\0').decode('latin-1'); q += 4 + L; return t
        name = s(); (np,) = struct.unpack_from('<I', d, q); q += 4
        parents = list(struct.unpack_from(f'<{np}I', d, q)); q += 4*np
        (ns,) = struct.unpack_from('<I', d, q); q += 4; states = []
        for _ in range(ns):
            t = s(); sid, z = struct.unpack_from('<2I', d, q); q += 8; states.append((t, sid, z))
        (nf,) = struct.unpack_from('<I', d, q); q += 4
        probs = [round(x, 3) for x in struct.unpack_from(f'<{nf}f', d, q)]; q += 4*nf
        assert q == start + sz, (name, hex(q), hex(start+sz))
        nodes.append(dict(id=nid, name=name, parents=parents, states=states, probs=probs, rect=rect))
        p = start + sz + (sz & 1)
    assert len(d) <= p <= len(d) + 1, (hex(p), len(d))  # last record may lack its pad byte
    return hdr, nodes
if __name__ == '__main__':
    for fn in sys.argv[1:]:
        hdr, nodes = parse(open(fn, 'rb').read()); byid = {x['id']: x['name'] for x in nodes}
        print(f'== {fn.split("/")[-1]}  {hdr}')
        for x in nodes:
            par = ', '.join(byid.get(i, str(i)) for i in x['parents'])
            st = ', '.join(f'{t}#{sid}' for t, sid, z in x['states'])
            print(f"  [{x['id']}] {x['name']!r} states=({st}) parents=({par}) P={x['probs']}")
