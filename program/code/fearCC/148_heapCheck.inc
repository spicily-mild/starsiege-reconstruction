// order 148 heapCheck, retail 0x4baab8, 76 B (cc_int): AssertISV on heapcheck() (RTL 0x6b111c, OHEAPCHK.C) with the file/line 0xf06 (3846), then "Heap is clean".
// The line number pushed by retail is the 1999 fearPlugin.cpp line 3846 (3846 = 0xf06): #line records it (the next source line is 3846).
#line 3846
AssertISV(heapcheck() != _HEAPCORRUPT, "Heap corrupt, report to Starsiege team");
globalConsole->printf("Heap is clean");
break;
