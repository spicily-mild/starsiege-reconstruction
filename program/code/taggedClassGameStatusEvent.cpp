// Reconstruction (NOT swappable; retail 1.000 0x425450-0x425458): Persistent::TaggedClass<GameStatusEvent>::initFields (a jump to Base::initPersistFields 0x564f74).
// Bounds (evidence): the class's vtable 0x6b8b14 holds create 0x4253dc (new GameStatusEvent), dump 0x425434 ("%8d %s\n") and initFields 0x425450. These three are the
// communal members of TaggedClass<GameStatusEvent>, emitted at the end of the PlayerManager file (static t of GameStatusEvent, PlayerManager.cpp IMPLEMENT_PERSISTENT_TAG).
// 0x425458-0x42591c is that file's type descriptor records (data in the code segment; 0x4254e0 is a 4 B `xor eax,eax; ret` virtual) and ends at the Vector<PlayerRep *>,
// ScoreRowInfo[4] block (end hint 0x42591c). 0x42591c-0x425a84 and 0x425a84 (~SimObject) belong to other files. So this range is the tail of the PlayerManager file, no file of its own.
// Compiling the static t here emits only the static initialiser (retail's is at 0x422974), no communals: nothing here can be swapped on its own.
// File name is a GUESS (0.3).
#include "PlayerManager.h"

Persistent::TaggedClass<GameStatusEvent> GameStatusEvent::t(GameStatusEventType);
