"""veh8: cut a part file from the draft: mkpart.py PARTNAME 'retail range text' FUNC_MARKER... (each marker is the text of the comment line "// 0xADDR" that starts a function; the function runs to the next "\n}\n")."""
import sys
name, rng = sys.argv[1], sys.argv[2]
src = open('recon/program/code/vehicle_m3.cpp').read()
inc = open('recon/program/tools_veh8/includes.txt').read()
out = ["// Reconstruction (part %s of the Vehicle file A between 0x46d6c4 and 0x4701c4, Starsiege-only; retail 1.000 %s; matcher veh8). A copy of the functions of vehicle_m3.cpp (draft, which holds the" % (name[len('vehicle_'):], rng),
       "// evidence and the other functions of the range). All names are GUESSES, see vehicle_p.h, vehicle_m.h, vehicle_m2.h and vehicle_m3.h.", inc.replace('#include "vehicle_m3.h"\n', '#include "vehicle_m3.h"\n') + ""]
for m in sys.argv[3:]:
    i = src.index(m)
    j = src.index("\n}\n", i) + 3
    out.append(src[i:j])
open('recon/program/code/%s.cpp' % name, 'w').write('\n'.join(out))
