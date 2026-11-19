#!/usr/bin/env python3
"""Print each PE file's debug directory entries: type, size, signature (NB09/NB10/NB11/RSDS/FB09...), and the pdb/dbg name.

Usage: python3 -I scripts/pe_debugdir.py FILE...     (paths as arguments; the files are only read)
pe_triage.py says only "codeview"; this says whether the symbols are inside the file (NB09/NB11: size is large) or in an
external .pdb (NB10/RSDS: about 60-90 bytes, names lost unless the .pdb is found), and gives the pdb path the developer built with.
Future uses: any new MSVC tool or dll from the archives; the pdb path alone often names the developer's source tree.
"""
import sys, struct, time
for p in sys.argv[1:]:
    try:
        b = open(p, 'rb').read()
        pe = struct.unpack_from('<I', b, 0x3c)[0]; nsec = struct.unpack_from('<H', b, pe + 6)[0]
        opt = pe + 24; osz = struct.unpack_from('<H', b, pe + 20)[0]; ts = struct.unpack_from('<I', b, pe + 8)[0]
        rva, sz = struct.unpack_from('<II', b, opt + 96 + 6 * 8)
        secs = [struct.unpack_from('<8sIIII', b, opt + osz + i * 40) for i in range(nsec)]
        o = next((rva - va + ro for n, vs, va, rs, ro in secs if va <= rva < va + max(vs, rs)), None)
        res = []
        for i in range(sz // 28 if o is not None else 0):
            ch, t, ma, mi, ty, sd, ar, pr = struct.unpack_from('<IIHHIIII', b, o + i * 28)
            sig = b[pr:pr + 4]; name = b''
            if sig == b'NB10': name = b[pr + 16:pr + 276].split(b'\0')[0]
            elif sig == b'RSDS': name = b[pr + 24:pr + 284].split(b'\0')[0]
            elif ty == 4: name = b[pr + 12:pr + 272].split(b'\0')[0]
            res.append('type%d size=%d %s %s' % (ty, sd, sig.decode('latin1') if sig.isalnum() else sig.hex(), name.decode('latin1')))
        print('%-44s %s | %s' % (p[-44:], time.strftime('%Y-%m-%d', time.gmtime(ts)), '; '.join(res) or 'no debug directory'))
    except Exception as e:
        print('%-44s error %s' % (p[-44:], e))
