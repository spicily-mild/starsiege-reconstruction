// written (dc_skel 2026-12-03), retail 0x4145af, 36 B
F(this)->curHerc->footprint = atoi(argv[1]);
break;
// atoi spill: retail stores argv[1] into a fresh frame slot before the call (mov [ebp-0x2a0],edx; mov ecx,[ebp-0x2a0]); not reproduced by atol/strtol/inline/local variants (6 tried)
