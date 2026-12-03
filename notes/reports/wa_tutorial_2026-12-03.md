# wa_tutorial 2026-12-03
SimGui::TutorialDelegate 0x54abe4-0x54ad2c: onMessage, showStep (0x54ac68), onAdd, onNewContentControl all EXACT (port_file.py 4/4). New private header recon/include/tutorialDelegate_p.h (names GUESSES 0.3; layout canvas@+0x58, step@+0x5c). Header request: persistent_p.h TutorialDelegate `body[8]` -> canvas/step. Ctor stays in persistent.cpp (create()).
```records
header_request:
  header: recon/include/persistent_p.h
  change: TutorialDelegate body[8] is Canvas *canvas @+0x58, int step @+0x5c (see tutorialDelegate_p.h)
  evidence: retail 0x54acd4 stores canvas at +0x58, 0x54ac68 stores step at +0x5c
```
