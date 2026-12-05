import sys; sys.path.insert(0,'recon/program/tools_c25/pe')
import pe
from pe import run,base,PA,R
a=base.index('case PlayerAddEventType:'); b=base.index('case PlayerRemoveEventType:')
seg=base[a:b]
body_start=seg.index('{\n')+2
V={}
# nested block
V['nest']=[(seg,seg[:body_start]+'{\n'+seg[body_start:].replace('         break;\n      }\n','         }\n         break;\n      }\n',1))]
# ev at function scope
V['fs']=[('   switch (event->type)\n   {\n      case SimCameraOrbitEventType:','   const PlayerAddEvent *ev;\n   switch (event->type)\n   {\n      case SimCameraOrbitEventType:'),(PA,'ev = (const PlayerAddEvent *) event;')]
# ev uses in if-guarded: wrap strcpys
V['ifw']=[(seg,seg.replace('if (ev->pid != manager->getId())','if (manager->getId() != ev->pid)'))]
# ev as SimEvent-derived non-const
V['nc']=[(PA,'PlayerAddEvent *ev = (PlayerAddEvent *) event;')]
# pid read once into a local
V['pid']=[(PA,PA+'\n         int pid = ev->pid;'),('rep->id = ev->pid;','rep->id = pid;'),('if (ev->pid != manager->getId())','if (pid != manager->getId())')]
# name pointers locals
V['nm']=[(PA,PA+'\n         const char *nm = ev->name;'),('strcpy(rep->name, ev->name);','strcpy(rep->name, nm);')]
for k in sys.argv[1:]: run(k,V[k])
