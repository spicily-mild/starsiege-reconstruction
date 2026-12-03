# wa_projectile 2026-12-03 (Projectile 0x4487dc-0x44f2d8)
PASS (swap_preflight): projectile_x1.cpp 44cfa8 (scheduleRemoval, 136 B, 100% port; SimMessageEvent::post(this, mgr time + 1.0f, 0)); projectile_x2.cpp 44bc0c (detonate, 73 B, explode() gets (char*)data+0x44 inline, no local).
Not exact: startFade 0x44a5d0 69.1% strict / 90.9% -S (register: retail t in ecx, data in eax; permuter no gain, 6 spellings); perpRatio 0x44ee04 67.5% strict / 92.8% -S (slot order of the temps; best draft work/wa_projectile/wa_projectile_l.cpp, permuter inline_var 73.5 raw); accelerate 0x449710 89.7% strict / 97.4% -S (register only, permuter none); findDef 0x4487dc 53.8% (projDefs is Vector<> in projectile_p.h, retail needs VectorPtr; the header copy in DatPlugin_p.h says so).
Blocked: canExplode 0x44b9ee (134 B): needs global 0x6b9cb8 (no name/declaration) and Point3F member at this+0x194.
Other open functions are ctors/dtor (C30) or large; NOT WORKED.
```records
header_request
  header: projectile_p.h
  change: projDefs declared VectorPtr<ProjDef *> (as DatPlugin_p.h) so Projectile::findDef 0x4487dc can match
  evidence: retail loads count 0x71e58c and array 0x71e598 per iteration, direct addresses; Vector<> draft 42.9%
class_run
  file: projectile
  retail_range: 0x4487dc-0x44f2d8
  runs: 1
  written: 6
  exact_swapped: 2
  exact_waiting: 0
  functional: 0
  diff: 4
  left: 38
  report: recon/notes/reports/wa_projectile_2026-12-03.md
```
