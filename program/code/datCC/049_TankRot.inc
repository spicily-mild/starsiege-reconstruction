// written (dc_skel 2026-12-03), retail 0x414ff5, 114 B
F(this)->curTank->rotMin = atof(argv[1]) * kDegToRad;
F(this)->curTank->rotSlow = atof(argv[2]) * kDegToRad;
F(this)->curTank->rotFast = atof(argv[3]) * kDegToRad - F(this)->curTank->rotSlow;
F(this)->curTank->rotW = atof(argv[4]) * kDegToRad;
break;
