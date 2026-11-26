// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiChatRecieve and SimGui::GuiChatController (the wait room's chat log and the
// "send to" button row). This file only holds the bounds and the evidence; the code is in the two parts simGuiChatRecieve_p1.cpp and
// simGuiChatRecieve_p2.cpp (run "chatrec", 2026-11-26; layout and names, all guesses except the RTTI names: recon/include/guiChatRecieve_p.h).
//
// BOUNDS (evidence): the brief's range 0x4f519c-0x4f63a4 is TWO 1999 files plus the head of a third, and the file before them is not whole in it:
//  * File A (GuiChatRecieve): code 0x4f50ec-0x4f58cb. It starts with three chat-dispatcher helpers 0x4f50ec/0x4f5128/0x4f5160 (byte-identical to
//    actionCoordinator_p1.cpp's chatSendDelayed/chatSendB/chatSendC at 0x45915c-0x4591d0: every file that includes the chat header gets its own copy
//    at its start; they are emitted even when unused, so here as plain functions with distinct names), then the constructor 0x4f519c (first user of
//    vtable 0x6d9a5c), ten functions, the eight 8-byte Responder thunks 0x4f5790-0x4f57d0 (the GUI file-end marker: "add eax,-0x6c / jmp"), then
//    the 244 B compiler helper block 0x4f57d8-0x4f58cb (the Axis/Timer inline set; not written, the delinker keeps it).
//    The eight thunks 0x4f50a4-0x4f50e4 before the helpers end the PREVIOUS file (their Responder vtable ends at 0x6d9a28).
//    Data 0x6d9a28-0x6d9baf: ".sae" ".dtb" ".dtf" (simAction.h first: the order is the header include order), "<F0>" "<F3>" "<F4>" "%s: %s" "%s", the type
//    descriptor pointer 0x6d9a50, the vtable 0x6d9a5c (66 slots), the Responder vtable 0x6d9b6c (ends 0x6d9bb0, dword aligned).
//  * File B (GuiChatController): code 0x4f58cc-0x4f6317: the same three helpers (0x4f58cc/0x4f5908/0x4f5940), the constructor 0x4f597c (first user
//    of vtable 0x6d9bfc), 13 functions, three inline virtuals (0x4f62f8 slot 43, 0x4f62fc/0x4f6304 slots 11/12) and the two Responder thunks
//    0x4f630c/0x4f6314. Data 0x6d9bb0-0x6d9d27: ".dtb" ".dtf" ".sae" (this file includes grdBlock.h and grdFile.h first), "Gui::NoAutoCreate"
//    twice (not merged), two empty strings, "Dlg::Error", the type descriptor pointer 0x6d9bf4, the vtable 0x6d9bfc (53 slots) and the Responder
//    vtable 0x6d9cd8 (ends 0x6d9d28).
//  * 0x4f631c is the GuiActiveArray constructor: the next file (guiActiveList_p1..p5, vtable 0x6d9d28 = the data right after file B's).
// Twins inside: 0x4f52f4 (ComboPopUp_4f52f4.cpp = GuiChatRecieve::onRender), 0x4f59c0 and 0x4f59d8 (ChatController_4f59c0.cpp = removeObject and
// onDeleteNotify of GuiChatController): their code is copied into the parts; the lead drops the two twin lines when a part holding them is swapped.
