# camorb helper (2026-11-22): funcdiff every written function of simCameraOrbit*.obj against its retail address; prints one line each.
# usage: .venv/bin/python -I recon/program/tools_camorb/fd.py [OBJ]   (SS_WORK=work/camorb)
import subprocess, sys, re
OBJ = sys.argv[1] if len(sys.argv) > 1 else 'work/camorb/simCameraOrbit.obj'
M = [('$bctr$qqrv', 0x40454c), ('resetView', 0x404968), ('$bdtr', 0x404988), ('drawHud', 0x4049e0), ('restoreTarget', 0x404cc0), ('processEvent', 0x404dec),
     ('onAdd', 0x404fd0), ('onRemove', 0x405090), ('onDeleteNotify', 0x4050c4), ('onSimActionEvent', 0x405174), ('sub_4053d4', 0x4053d4), ('initAxes', 0x405418),
     ('processQuery', 0x4054ac), ('onSimCameraQuery', 0x405518), ('onSimObjectTransformQuery', 0x4055c8), ('updateAxes', 0x405610), ('update$', 0x40565c)]
extra = sys.argv[2:]
for a in extra:
    n, ad = a.split('=')
    M.append((n, int(ad, 16)))
for sym, ad in M:
    p = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', OBJ, sym, hex(ad), '-S'], capture_output=True, text=True)
    out = p.stdout.strip().split('\n')
    if not out or 'not found' in out[0]:
        print('%-28s %x  not found' % (sym, ad)); continue
    m = re.search(r'compiled (\d+) B.*retail \w+, (\d+) B.*similarity ([\d.]+)%', out[0])
    ident = 'identical' in p.stdout
    print('%-26s %x  %s  %s' % (sym, ad, 'IDENT-S' if ident else '       ', ('ours %s B retail %s B sim %s%%' % m.groups()) if m else out[0][:60]))
