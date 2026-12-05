# usage: .venv/bin/python -I recon/program/tools_c25/tab/run.py  (SS_WORK=work/c25_tab) ; prints one table of variants for loadTabBitmaps
import os,re,subprocess,sys
R=os.getcwd(); src=open(R+'/recon/program/code/guiTabCtrl.cpp').read()
old=src[src.index('            for (int i = 0; i < tabBma->getCount(); i++)'):src.index('         }\n      }\n   }\n}\n\n// 0x4f3b48')]
V={
'base':old,
'namedlast':'''            for (int i = 0; i < tabBma->getCount(); i++)
               tabBma->getBitmap(i)->attribute |= 1;
            GFXBitmap *bm = tabBma->getBitmap(13);
            extent.y = bm->getHeight();
''',
'namedloop':'''            for (int i = 0; i < tabBma->getCount(); i++)
            {
               GFXBitmap *b = tabBma->getBitmap(i);
               b->attribute |= 1;
            }
            extent.y = tabBma->getBitmap(13)->getHeight();
''',
'bothnamed':'''            for (int i = 0; i < tabBma->getCount(); i++)
            {
               GFXBitmap *b = tabBma->getBitmap(i);
               b->attribute |= 1;
            }
            GFXBitmap *bm = tabBma->getBitmap(13);
            extent.y = bm->getHeight();
''',
'ideclared':'''            int i;
            for (i = 0; i < tabBma->getCount(); i++)
               tabBma->getBitmap(i)->attribute |= 1;
            extent.y = tabBma->getBitmap(13)->getHeight();
''',
'height_field':'''            for (int i = 0; i < tabBma->getCount(); i++)
               tabBma->getBitmap(i)->attribute |= 1;
            extent.y = tabBma->getBitmap(13)->height;
''',
'whileloop':'''            int i = 0;
            while (i < tabBma->getCount())
               tabBma->getBitmap(i++)->attribute |= 1;
            extent.y = tabBma->getBitmap(13)->getHeight();
''',
'lasttwice':'''            for (int i = 0; i < tabBma->getCount(); i++)
               tabBma->getBitmap(i)->attribute |= 1;
            extent.y = tabBma->getBitmap(13)->getHeight();
''',
}
only=sys.argv[1:]
for k,v in V.items():
    if only and k not in only: continue
    d=R+'/recon/program/code/guiTabCtrl_c25tab.cpp'
    open(d,'w').write(src.replace(old,v))
    p=subprocess.run([R+'/.venv/bin/python','-I',R+'/scripts/try_func.py',d,'loadTabBitmaps','0x4f3a20'],capture_output=True,text=True,env=os.environ)
    o=p.stdout.splitlines(); print('%-14s %s'%(k,(o[0] if o else p.stderr[-200:])))
