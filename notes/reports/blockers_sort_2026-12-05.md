# Blockers sort, 186th (2026-12-05): scripts/probes/blockers_sort.py, then the lead's reading

```
SPELL     0 vehicle_p2h (Vehicle aiTick)           0x47b56c   functional 1244B functional (-S identical); blocks a part 0x47b56c-0x47ba48
SPELL     0 simGuiPlayerList.cpp (0x4e43a4-0x4e4a6 0x4e43a4   unstarted 348B   retail reloads b->team before the team compare, ours reuses the register; 5 spellings + pe
SPELL     0 AI pilot maneuver file tail (0x42d904- 0x429e54   functional 452B  C117 zero-register order of the inline event constructor in p33
SPELL     0 fearPlugin_cc.cpp (ESBasePlugin::conso 0x4afd38 ( unstarted 47668B register allocation of a/b not solved (8 variants); stop rule
OTHER     0 glidesfc 0x6296c8 static init          0x6296c8   unstarted 64B    
PLACE  1787 recon/program/code/esCSDelegate.cpp (0 0x45d5c8   unstarted 2608B  sendConnectInfo is SAME-SHAPE (180th, pairs.clear() before the list pointer) and q1 extend
PLACE  1700 simGuiPhoneList.cpp (0x4e6678-0x4e7134 0x4e6cf4   unstarted 200B   strict -S 100% but retail does not thread the first inline-strcmp jne (jumps to a second j
PLACE   932 esCSDelegate_p2 (0x45fa54, gotGameInfo 0x45fa54   unstarted 304B   with the two pins even the stage-3 (delinked only) relink differs (120,013 B) and M4+ 1.3 
PLACE   676 csDelegate_p2.cpp (search-path/volume  0x4610b8   unstarted 204B   flushSearchPath, the CD-ROM test, isVolumeOpen, closeNetVolume exact, but their literals a
PLACE   432 simGuiFireChainController.cpp (0x4fc40 0x4fc83c   unstarted 1000B  onRender -S 85% (965 B vs 996 B), setVehicle 0x4fc5fc -S 96.7%, applyGroups 0x4fc774 -S 98
PLACE   397 simGuiHudAimRet.cpp (HudMtrAimReticle  0x51d428   unstarted 5256B  ctor exact modulo relocation needs the whole class; the DIFF functions are first drafts fr
PLACE   316 recon/program/code/hostDelegate_zc.cpp 0x533084   unstarted 156B   fillGameTypeCombo+updatePreview exact but literals (0x6e2aae) not contiguous with the prev
PLACE   240 simGuiScrollCtrl ctor group            0x5c8c68   unstarted 176B   exact in the whole file
PLACE   164 simGuiAddrList.cpp (0x4e3b9c-0x4e42b0; 0x4e3c58   unstarted 848B   onRender -S 92.3% (retail reloads cellHeight and textList.size() from memory each use, as 
PLACE   100 hostDelegate_z2 (compareNames 0x530f68 0x530f68   unstarted 100B   not linked at its place: code 100 B short after helperSet_530e74 (152nd check); try a publ
PLACE     0 glidesfc_p12 (NearestPow, plugCallback 0x626600   unstarted 36B    draft recon/program/tools_glidesfc/glidesfc_p12.txt
PLACE     0 simGuiScanxEntry.cpp (whole file 0x501 0x5011fc   unstarted 232B   main file lacks the ctor, the thunks 0x501cf0-0x501d38 and the inline block 0x501d38-0x501
PLACE     0 simGuiMisBriefController.cpp (ctor 0x4 0x4fd294   unstarted 2024B  the constructor emits the vtable and thunks (C30); startBriefing's data run 0x6da7cc-0x6da
PLACE     0 fearGuiTextFormat.cpp (GuiTextWrap 0x4 0x4ff944   unstarted 688B   both at the stop rule; the GuiTextWrap constructor 0x4ff88c and the thunks 0x4ffef4-0x4fff
PLACE     0 recon/program/code/DatPlugin_p2.cpp (r 0x418c7c   unstarted 8B     not written
PLACE     0 Vehicle file B tail (0x47f0c4-0x47f110 0x47f0c4   unstarted 76B    nothing to write: it comes with the last part of file B once the file's functions up to 0x
PLACE     0 esCSDelegate_p2.cpp (0x45fa54, data 0x 0x460ae4;  unstarted 84B    pinning them moves every file after volstrm 0x562568 by -80 B and after 0x5cabec by -40 B:
PLACE     0 recon/program/code/staticShape_q2.cpp  0x457518   unstarted 88B    part data, not code (see report)
STALE  1724 joinDelegate_z1 (x1 + ctor 0x535f74 +  0x536214   matching 768B    z1's _DATA ends mid-dword at 0x6e36be; the relink pads the shared dword with 00 (152nd che
STALE   544 simGuiShutDownNotifyController.cpp (0x 0x5068ac   matching 116B    dynamic_cast vptr argument: retail mov edx,[ebx]/xor edx,edx/push edx, ours eax; tried man
STALE   528 esBeamRenderImage_p14.cpp              0x4913a8   matching 200B    RESOLVED 2026-11-28 (tc_dataorder): 1-byte vtable placeholder + pin @ESBeam@3 6c766c; p13 
STALE   260 vehicle_p1 (Vehicle aiArtilleryFired,  0x4798f4   matching 96B     resolveScripts, findGhostPlayer, aiArtilleryFired, aiArtilleryFire exact; RESOLVED 2026-12
STALE   238 recon/program/code/herc_p1.cpp (loadSo 0x49c2e0   matching 240B    exact (183rd). The placement logs with and without the line differ ONLY in herc_p1e's own 
STALE   140 guiCellList.cpp                        0x4e7718   matching 68B     not a code difference: swapping them gives UNRESOLVED-AFTER-SWAP; the twin's stand-in name
STALE     0 esDamage_p2 (Damage/ESDamage 0x4624e0- 0x462e44   matching 220B    28 DIFF functions; adjustAll and addProfile at the stop rule after three spellings each; t
STALE     0 esCSDelegate (0x45e084-0x45eed0, 3.9 K 0x45e084   matching 72B     two functions short of a part
STALE     0 glidesfc (16 DIFF functions)           0x6285bc   matching 588B    RegisterTexture, HandleSet*, EmitPoly*, bitmapDraw, DrawBitmap2d_*, FlushTexture, _setPale
STALE     0 DONE 2026-11-29: teamHost_p3 swapped ( 0x41977c   matching 196B    relink layout after the swap, not the function bytes; cause: delink_retail.py carried the 
STALE     0 esDamage_p2x1.cpp (0x462e44: adjustAll 0x462f20   matching 64B     RESOLVED 2026-12-03 (151st): ilink32 unresolved externals: rename the callers to the part'
STALE     0 vehicle_m4a2.cpp (0x46b474, m4a + 0x46 0x46b50b   ?                RESOLVED 2026-12-03 (151st): wrong callee name in vehicle_m4.new.cpp at that call -- Vehic
STALE     0 vehicleOrders_p16b.cpp 0x4aca9c, vehic 0x4ac1d4   matching 32B     RESOLVED 2026-12-03 (151st): test the two lines alone on the passing list (own SS_WORK/SS_
SPELL 4 rows 0 B | OTHER 1 rows 0 B | PLACE 18 rows 6744 B | STALE 13 rows 3434 B | left out (no leading round count): 19 rows
```

Lead's reading: keyword PLACE rows FireChain, AddrList, PhoneList, MisBrief, TextFormat, HudAimRet, ScanxEntry are code differences (spelling-workable) beside their data placement; STALE comes from RESOLVED text or the blocker now matching (ShutDownNotify 0x5068ac is matching 100%); esCSDelegate onConnectionAccepted and fearPlugin case 61 are at the stop rule (185th, 8 variants), not swarmed; C117 aiTick gets one C137-style round only. Strict figures measured 19:45 before the swarm: comparePlayers 98.0, removeEntry SAME-SHAPE but 208 vs 200 B, FireChain applyGroups 87.5 setVehicle 75.6 onRender 43.0, AddrList addAddress 88.1 onRender 76.5, TextFormat write 82.0 TextWrap onRender 71.1, MisBrief onMessage 81.8 buildLists 60.4, aiTick 98.3.
