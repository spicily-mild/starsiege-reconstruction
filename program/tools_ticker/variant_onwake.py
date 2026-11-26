# tries spellings of GuiTickerControl::onWake's prologue in simGuiTicker.cpp (draft); prints similarity for each
import subprocess,re,sys,shutil
P='recon/program/code/simGuiTicker.cpp'
orig=open(P).read()
a=orig.index("   int idx = 0;\n   int low")
b=orig.index("   while (idx < scanXEntries.size())")
variants={
'A':"""   int high = gSaveGame.campaign->intfe78;
   int low = gSaveGame.campaign->intfe74;
   int idx = 0;
   ScanXEntry **p = scanXEntries.begin();
   for (; idx < scanXEntries.size(); p++)
   {
      if ((*p)->id >= low)
         break;
      idx++;
   }
""",
'B':"""   int high = gSaveGame.campaign->intfe78;
   int low = gSaveGame.campaign->intfe74;
   ScanXEntry **p = scanXEntries.begin();
   int idx = 0;
   for (; idx < scanXEntries.size(); p++)
   {
      if ((*p)->id >= low)
         break;
      idx++;
   }
""",
'C':"""   int idx = 0;
   int high = gSaveGame.campaign->intfe78;
   for (ScanXEntry **p = scanXEntries.begin(); idx < scanXEntries.size(); p++)
   {
      if ((*p)->id >= gSaveGame.campaign->intfe74)
         break;
      idx++;
   }
""",
'D':"""   int idx = 0;
   int high = gSaveGame.campaign->intfe78;
   int low = gSaveGame.campaign->intfe74;
   for (ScanXEntry **p = scanXEntries.begin(); idx < scanXEntries.size(); p++)
   {
      if ((*p)->id >= low)
         break;
      idx++;
   }
""",
}
for k,v in variants.items():
    open(P,'w').write(orig[:a]+v+orig[b:])
    subprocess.run(['.venv/bin/python','-I','scripts/port_file.py',P],capture_output=True)
    r=subprocess.run(['.venv/bin/python','-I','scripts/funcdiff.py','work/ticker/simGuiTicker.obj','@onWake','0x4df01c'],capture_output=True,text=True)
    print(k,r.stdout.splitlines()[0][-60:] if r.stdout else r.stderr[-200:])
open(P,'w').write(orig)
