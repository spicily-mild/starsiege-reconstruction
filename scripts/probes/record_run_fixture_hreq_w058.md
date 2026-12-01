# Gate fixture of record_run.py `header_request` (P7, 2026-11-30): W-058 of tables/workarounds.csv as a header request.

```records
header_request:
  header: esNavMarker_p.h
  change: include vehicle_p.h and hudManager_p.h instead of the stand-in classes Vehicle and SimGui::HudManager (W-058); then the vehicle_m5 parts and the draft call ESNavMarker::setEnabled 0x488e48 and ESNavMarkerEvent::post 0x489610 by name instead of sub_488e48/sub_489610/sub_4885a8 (blocker row 22)
  evidence: W-058 (relink 2026-11-30: ilink32 Unresolved external sub_488e48(NavMarker*,bool) and sub_489610 from vehicle_m5f without the names)
```
