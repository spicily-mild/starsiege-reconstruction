"""fearcc8 (171st): case 165 checkDiskFreeSpace variants for retail's dead `jmp 0x4bb436` (0x4bb3d4) after the Ex then-part.
usage (repo root): python3 -I recon/program/tools_fearcc8/v165.py  -- writes each variant into the private copy work/fearcc8, scores --case 165, restores."""
import subprocess, os, sys
INC = 'work/fearcc8/code/fearCC/157_checkDiskFreeSpace.inc'
orig = open('recon/program/code/fearCC/157_checkDiskFreeSpace.inc').read()
A = """   if (getDiskFreeSpaceEx)
   {
      if (!getDiskFreeSpaceEx(0, &freeBytes, &totalBytes, &totalFree))
      {
         globalConsole->printf("call to GetDiskFreeSpaceEx() failed");
         break;
      }
   }
   else
"""
V2 = {
 'decl_in_then': (A, A.replace("""   {
      if (!getDiskFreeSpaceEx""", """   {
      ULARGE_INTEGER totalBytes, totalFree;
      if (!getDiskFreeSpaceEx"""), "   ULARGE_INTEGER freeBytes, totalBytes, totalFree;", "   ULARGE_INTEGER freeBytes;"),
 'ex_result_dead_ok': (A, A.replace("""         break;
      }
   }
""", """         break;
      }
      kernel = kernel;
   }
"""), None, None),
}
V = {
 'ifelse_empty_then': A.replace("""      if (!getDiskFreeSpaceEx(0, &freeBytes, &totalBytes, &totalFree))
      {""", """      if (getDiskFreeSpaceEx(0, &freeBytes, &totalBytes, &totalFree))
         ;
      else
      {"""),
 'eq_false': A.replace("if (!getDiskFreeSpaceEx(0, &freeBytes, &totalBytes, &totalFree))", "if (getDiskFreeSpaceEx(0, &freeBytes, &totalBytes, &totalFree) == FALSE)"),
 'named_ok': A.replace("if (!getDiskFreeSpaceEx(0, &freeBytes, &totalBytes, &totalFree))", "BOOL ok = getDiskFreeSpaceEx(0, &freeBytes, &totalBytes, &totalFree);\n      if (!ok)"),
 'no_braces_then': A.replace("""   {
      if (!getDiskFreeSpaceEx(0, &freeBytes, &totalBytes, &totalFree))
      {
         globalConsole->printf("call to GetDiskFreeSpaceEx() failed");
         break;
      }
   }
""", """      if (!getDiskFreeSpaceEx(0, &freeBytes, &totalBytes, &totalFree))
      {
         globalConsole->printf("call to GetDiskFreeSpaceEx() failed");
         break;
      }
"""),
 'empty_stmt_after': A.replace("""         break;
      }
   }
""", """         break;
      }
      ;
   }
"""),
 'do_while0': A.replace("""         break;
      }
   }
""", """         break;
      }
      else {}
   }
"""),
}
os.environ['SS_WORK'] = 'work/fearcc8'
V = {}
for k, (a, rep, d0, d1) in V2.items():
    src = orig.replace(a, rep)
    if d0: src = src.replace(d0, d1)
    open(INC, 'w').write(src)
    out = subprocess.run(['recon/program/tools_cc_skel/score_private.sh', '--case', '165'], capture_output=True, text=True).stdout
    row = [l for l in out.splitlines() if l.startswith('165 ')]
    print(f'{k:20s} {(out.splitlines() or ["?"])[0]:12s} {row[0] if row else "NO ROW / compile error"}')
for k, rep in V.items():
    assert A in orig
    open(INC, 'w').write(orig.replace(A, rep))
    out = subprocess.run(['recon/program/tools_cc_skel/score_private.sh', '--case', '165'], capture_output=True, text=True).stdout
    whole = out.splitlines()[0] if out else '?'
    row = [l for l in out.splitlines() if l.startswith('165 ')]
    print(f'{k:20s} {whole:12s} {row[0] if row else "NO ROW / compile error"}')
open(INC, 'w').write(orig)
