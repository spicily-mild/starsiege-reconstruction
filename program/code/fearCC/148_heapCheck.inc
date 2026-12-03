// order 148 heapCheck, retail 0x4baab8, 76 B (cc_int): AssertISV on heapcheck() (RTL 0x6b111c, OHEAPCHK.C) with the file/line 0xf06 (3846), then "Heap is clean".
AssertISV(heapcheck() != _HEAPCORRUPT, "Heap corrupt, report to Starsiege team");
globalConsole->printf("Heap is clean");
break;
