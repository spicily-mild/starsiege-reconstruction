# SimGui::SmackerCtrl run (2026-11-23)
File: recon/program/code/fearGuiSmacker.cpp + recon/include/smackerCtrl.h (private header). Back-port of tribes/program/code/fearGuiSmacker.cpp (the brief said Starsiege-only; the Tribes file exists, the header does not).
Bounds: 0x4e1624 (ctor) to 0x4e2504 (ten Responder thunks; slot-2 inline version() is the first). GuiSPHelpCtrl (0x4e250c) left out: starts the next file; its vtable follows this file's Responder vtable with no literals between.
Data 0x6d75a8: statics (hSmacker, count, 13 FN_Smack*, version=1 at 0x6d75e4), .sae/.dtb/.dtf (C38), smackW32 literals, "IDSMK_*", "*".
All 19 functions EXACT, whole file placed (WHOLE), gate ALL CHECKS PASSED. No UNRESOLVED-AFTER-SWAP.
Retail differences from Tribes: no onKeyDown/onMouseDown; volume uses GWMain::foreground (0.9x+0.1 / 0.6x); finished -> posts message -1 only when movieDoneTag != 0 and onSimMessageEvent tests message == -1; inspectRead does not store smkTag (opens newTag directly); onPreRender tests isVisible() (flags bit 0) not active; openSmacker ends volume = 0 (Tribes 1.0f); ctor lacks finished init.
Guesses: Smack struct is the public smack.h layout (verified offsets); FN_Smack* arg lists from the @N suffixes.
Layout: bmp +0x1bc, cBmp +0x1c0 (0x28), remap[256] +0x1e8, smk +0x2e8, smkTag +0x2ec, loop +0x2f0, movieDoneTag +0x2f4, preload +0x2f8, stretch +0x2f9, palStart +0x2fc, palColors +0x300, paused +0x304, finished +0x305, volume +0x308 = 0x30c. GuiHeadAnimate can derive from it.
Swaps line: recon/program/code/fearGuiSmacker.cpp 4e1624 6d75a8
