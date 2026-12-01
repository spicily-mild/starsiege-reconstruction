# Gate fixture of record_run.py `header_request` (P7, 2026-11-30): the three header requests of
# recon/notes/reports/comptype_2026-11-29.md line 45, as the agent would have written them.

```records
header_request:
  header: mountable_p.h
  change: name the dword at +4 of MountableDefinition (compared by 0x4192dc)
  evidence: comptype run 2026-11-29: 0x4192dc compares +4 of the definition record (report line 45)
header_request:
  header: vehicle_p.h
  change: CompRec (+4 typeMask, +0x10 level, +0x14 mask) is the same record as mountable_p.h's MountableDefinition (+0x14 kind): reconcile into one class
  evidence: comptype run 2026-11-29 (report line 45): both views are read by the compType file's functions at the same offsets
header_request:
  header: vehicle_p.h
  change: sub_419278 takes only the mask: fix its signature and the vehicle_p1* callers
  evidence: comptype run 2026-11-29 (report line 45): retail 0x419278 reads only eax (ecx and edx are written before any read; retdis.py, 132nd)
```
