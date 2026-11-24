import subprocess,sys
args=["@ESMain@start$qqrv","0x4019c4",
"""   SimSet *tmp = dynamic_cast<SimSet *>(mgr->findObject(SimTimerSetId));
   if (tmp)
   {
      mgr->unregisterObject(tmp);
      delete tmp;
   }
   SSTimerSet *timers = new SSTimerSet((SimObjectId)SimTimerSetId, 0.03333333f);
   timers->setFullMasks(0x40480300, 0x22000000);
   timers->setDoubleMasks(0, 0);
   mgr->addObject(timers);""","""   SimSet *tmp = dynamic_cast<SimSet *>(mgr->findObject(SimTimerSetId));
   if (tmp)
   {
      mgr->unregisterObject(tmp);
      delete tmp;
   }
   tmp = new SSTimerSet((SimObjectId)SimTimerSetId, 0.03333333f);
   static_cast<SSTimerSet *>(tmp)->setFullMasks(0x40480300, 0x22000000);
   static_cast<SSTimerSet *>(tmp)->setDoubleMasks(0, 0);
   mgr->addObject(tmp);""",
"""   SimSet *set = new SimSet(false);
   IdSetter::set(set, 0x271);
   mgr->addObject(set);
   set = new SimSet(false);
   mgr->addObject(set);
   mgr->assignName(set, "squad");""","""   tmp = new SimSet(false);
   IdSetter::set(tmp, 0x271);
   mgr->addObject(tmp);
   tmp = new SimSet(false);
   mgr->addObject(tmp);
   mgr->assignName(tmp, "squad");""",
"""   SimObject *obj = new SimObject;
   IdSetter::set(obj, 0x28c);
   mgr->addObject(obj);""","""   tmp = (SimSet *)new SimObject;
   IdSetter::set(tmp, 0x28c);
   mgr->addObject(tmp);"""]
subprocess.run(["python3","/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_esmain/try.py"]+args)
