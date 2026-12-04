// written (dc_skel 2026-12-03), retail 0x41510c, 99 B
F(this)->curTank->sound = atoi(argv[1]);
if (argc > 2)
   F(this)->curTank->soundFlag = !(argv[2][0] == '0' || argv[2][0] == 'f' || argv[2][0] == 'F');
break;
