// order 158 createSSMutex, retail 0x4bb499, 47 B (0x6b3076(0, 1, "StarSiege") CreateMutex; 0x6b3118 GetLastError == 0xb7 (ERROR_ALREADY_EXISTS) -> 0x6b1880(1) exit)
// retail: je (no mutex) to the same exit(1) call as the already-exists test, so the condition is `!mutex || exists`.
if (!CreateMutex(0, TRUE, "StarSiege") || GetLastError() == ERROR_ALREADY_EXISTS)
   exit(1);
break;
