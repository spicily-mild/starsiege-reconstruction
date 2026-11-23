// 0x549fc0 (slot 29). Retail spills the newGui argument (push ecx / mov [esp],ecx) and pops it at the end: 5 bytes, no source form found
// (tried a dead local, a test, a call, an empty inline); everything else is identical.
void InputConfigDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   Console->evaluate("clientCursorOn();", false);
   fillActionMaps();
   selectFileName();
   updateButtons();
}

