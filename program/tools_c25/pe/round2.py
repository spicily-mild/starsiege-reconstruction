import sys; sys.path.insert(0,'recon/program/tools_c25/pe')
import pe
from pe import run,base,V as PV
V={}
SD='squadDefs[i]->aiData'
# j used for both calls via a local reference
V['jref']=[('squadmates[j]->sub_4793c4();\n                        squadmates[j]->clearAIUnknown();','Vehicle *sm = squadmates[j];\n                        sm->sub_4793c4();\n                        sm->clearAIUnknown();')]
V['m2']=PV['m1']
V['m2pid']=PV['m1']+[(pe.PA,pe.PA+'\n         int pid = ev->pid;'),('rep->id = ev->pid;','rep->id = pid;'),('if (ev->pid != manager->getId())','if (pid != manager->getId())')]
# i compared in the condition (non-reducible)
V['icond']=PV['m1']+[('if (squadDefs[i] && squadVehicles[i].size)','if (i < 4 && squadDefs[i] && squadVehicles[i].size)')]
V['jcond']=PV['m1']+[('for (int j = 0; j < squadmates.size(); j++)','for (int j = 0; j < squadmates.size() && j < 3; j++)')]
V['def']=PV['m1']+[('Vehicle *mate = loadVehicleFromMemory(','const SquadDef *def = squadDefs[i];\n                           Vehicle *mate = loadVehicleFromMemory('),('mate->setPilotId(squadDefs[i]->aiData);','mate->setPilotId(def->aiData);')]
for k in sys.argv[1:]: run(k,V[k])
