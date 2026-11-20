# Twin job job12 (job12:rest): 7 functions, 131 B

Goal: for each target below, write C++ in `work/twins/job12/code/job12.cpp` that compiles to the same code as retail.
Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and
offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right
offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/job12/code/job12.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.

## target 0x54ee30 (20 B), twin 0x66565c IRCClient::processEvent (similarity 1.0)
Twin source (recon/common/code/ircClient.cpp, symbol @IRCClient@processEvent$qqrpx8SimEvent):
```cpp
bool IRCClient::processEvent(const SimEvent* event)
{
   switch (event->type)
   {
      onEvent(SimFrameEndNotifyEvent);
      default:
         return (false);
   }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimSoundCockpit__processEvent @ 0x54EE30
// [carried:vtable-override] SimSoundCockpit::processEvent

/* [carried:vtable-override] SimSoundCockpit::processEvent */

undefined4 SimSoundCockpit__processEvent(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  if (*(int *)(param_2 + 4) == 0x420) {
    uVar1 = FUN_0054ef0c();
    return uVar1;
  }
  return 0;
}
```

## target 0x528e78 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
Twin source (recon/simgui/code/simGuiCanvas.cpp, symbol @SimGui@Canvas@paint$qqrv):
```cpp
void Canvas::paint()
{
   resetUpdateRegions();
   GWCanvas::paint();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00528e78 @ 0x528E78
// [vtable] SimGui::HudDlgPrefPopUp slot 44

/* [vtable] SimGui::HudDlgPrefPopUp slot 44 */

void FUN_00528e78(undefined4 param_1)

{
  SimGui__HudTitleWin__onWake(param_1);
  FUN_0052958c(param_1);
  return;
}
```

## target 0x4ff6f4 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
Twin source (recon/simgui/code/simGuiCanvas.cpp, symbol @SimGui@Canvas@paint$qqrv):
```cpp
void Canvas::paint()
{
   resetUpdateRegions();
   GWCanvas::paint();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004ff6f4 @ 0x4FF6F4
// [vtable] SimGui::GuiScoreBoardController slot 11

/* [vtable] SimGui::GuiScoreBoardController slot 11 */

void FUN_004ff6f4(undefined4 param_1)

{
  SimpleText__inspectRead(param_1);
  FUN_004ff270(param_1);
  return;
}
```

## target 0x4ee1cc (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
Twin source (recon/simgui/code/simGuiCanvas.cpp, symbol @SimGui@Canvas@paint$qqrv):
```cpp
void Canvas::paint()
{
   resetUpdateRegions();
   GWCanvas::paint();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004ee1cc @ 0x4EE1CC
// [vtable] SimGui::GuiPlayerInfoController slot 14

/* [vtable] SimGui::GuiPlayerInfoController slot 14 */

void FUN_004ee1cc(undefined4 param_1)

{
  FUN_004ee214(param_1);
  Control__onRemove(param_1);
  return;
}
```

## target 0x4d6550 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
Twin source (recon/simgui/code/simGuiCanvas.cpp, symbol @SimGui@Canvas@paint$qqrv):
```cpp
void Canvas::paint()
{
   resetUpdateRegions();
   GWCanvas::paint();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004d6550 @ 0x4D6550
// [vtable] SimGui::GuiProfilePack slot 14

/* [vtable] SimGui::GuiProfilePack slot 14 */

void FUN_004d6550(undefined4 param_1)

{
  Control__onRemove(param_1);
  FUN_004d6564(param_1);
  return;
}
```

## target 0x4bec80 (18 B), twin 0x6a36e0 BayWatch::onIDM_BW_DEBUG (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_DEBUG$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_DEBUG( HWND, UINT )
{
   DebugBreak();      
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimGui__GuiCanvas__onActivate @ 0x4BEC80
// [carried:vtable-override] SimGui::GuiCanvas::onActivate

/* [carried:vtable-override] SimGui::GuiCanvas::onActivate */

void SimGui__GuiCanvas__onActivate(void)

{
  FUN_00568fb0();
  return;
}
```

## target 0x4592e0 (17 B), twin 0x665648 IRCClient::onDeleteNotify (similarity 1.0)
Twin source (recon/common/code/ircClient.cpp, symbol @IRCClient@onDeleteNotify$qqrp9SimObject):
```cpp
void IRCClient::onDeleteNotify(SimObject *object)
{
   if (notifyObject == object)
      notifyObject = NULL;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004592e0 @ 0x4592E0
// [vtable] ActionCoordinator slot 18

/* [vtable] ActionCoordinator slot 18 */

void FUN_004592e0(int param_1,int param_2)

{
  if (param_2 == *(int *)(param_1 + 0x8c)) {
    *(undefined4 *)(param_1 + 0x8c) = 0;
  }
  return;
}
```

