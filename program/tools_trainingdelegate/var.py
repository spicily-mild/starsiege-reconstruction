import sys,subprocess,re
base=open('recon/program/tools_trainingdelegate/base.txt').read()
A="gSaveGame.flag16f0 && gSaveGame.campaign->flagfe80"
S='stricmp(Console->evaluate("TRMissionObjStatus();", true, 0, 0), "ALL_COMPLETED") == 0'
old=base[base.index("   bool completed;"):base.index("   missionBriefFlush();\n   datRegistry")]
bvars={
'b1':"   bool completed = %s && %s;\n"%(A,S),
'b2':"   bool completed;\n   if (%s)\n      completed = %s;\n   else\n      completed = false;\n"%(A,S),
'b3':"   bool completed = false;\n   if (%s)\n      completed = %s ? true : false;\n"%(A,S),
'b4':"   bool completed = ((%s) && %s) != 0;\n"%(A,S),
'b5':"   bool completed;\n   if (%s)\n      completed = !!(%s);\n   else\n      completed = false;\n"%(A,S),
}
pvars={
'p1':"      missions.push_back(static_cast<TrainingMission *>(entries[i].object));",
'p2':"      missions.push_back((TrainingMission *) entries[i].object + 0);",
'p3':"      missions.push_back(i >= 0 ? (TrainingMission *) entries[i].object : 0);",
'p4':"      missions.push_back((TrainingMission *) (long) entries[i].object);",
}
for b in bvars:
  for pn in ['p1','p4','p3']:
    t=base.replace(old,bvars[b]).replace("   for (i = 0; i < datRegistry.lists[7].size(); i++)\n      missions.push_back(static_cast<TrainingMission *>(datRegistry.lists[7][i].object));","   Vector<DatEntry> &entries = datRegistry.lists[7];\n   for (i = 0; i < entries.size(); i++)\n"+pvars[pn])
    open('recon/program/code/trainingDelegate.cpp','w').write(t)
    r=subprocess.run(['python3','scripts/port_file.py','recon/program/code/trainingDelegate.cpp'],capture_output=True,text=True).stdout
    m=[l for l in r.splitlines() if 'fillList' in l]
    print(b,pn,m[0][-110:] if m else r[:200])
