// 0x547b64 (C30: emits the vtable and the Responder thunk)
InputConfigDelegate::InputConfigDelegate()
   : pending(5)
{
   canvas = 0;
   def = 0;
   freshPage = true;
   dirty = false;
   saveAndExit = false;
}

