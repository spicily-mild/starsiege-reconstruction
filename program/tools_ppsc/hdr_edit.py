# header edit for the scope function (needs recon/include writable: no check_state running)
p='/home/olli/claude/transfer/linux_kit/starsiege/recon/include/playerPacketStream_p.h'
s=open(p).read()
s=s.replace('#include "tVector.h"\n#include "vehicle_m.h"\n\nextern Vector<SimNetObject*> oneShotList;   // 0x71ee3c (GUESS name and element type 0.3; defined in oneShotScoper.cpp)\n','#include "tVector.h"\n#include "vehicle_m.h"\n#include "oneShotScoper_p.h"    // oneShotList (0x71ee3c, defined in oneShotScoper.cpp) and OneShotScoper\n#include "simContainer.h"\n#include <m_dot.h>\n')
open(p,'w').write(s)
