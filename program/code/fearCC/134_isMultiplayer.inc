// order 134 isMultiplayer, retail 0x4b9ec8, 30 B (the scout note had true/false the other way round; disassembly: byte == 0 -> "true")
if (!isMultiplayerFlag) return "true";
return "false";
