# wa_vehicon: SimGui::GuiVehIcon 0x4d55ec-0x4d5770
Range holds 49 this-adjusting thunks (`add eax,-0x6c; jmp target`, first is `mov al,1; ret` at 0x4d55ec, an inline virtual) in a communal block. They are emitted by the class vtable/constructor (C30), not separate functions. simGuiVehIcon_p1 is swapped (502db0). Nothing written.
```records
log
  session: wa_vehicon 2026-12-03
  text: 0x4d55ec-0x4d5770 is 49 vtable thunks of GuiVehIcon (ctor-emitted), not worked
```
