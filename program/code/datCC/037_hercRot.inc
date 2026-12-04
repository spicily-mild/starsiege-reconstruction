// written (dc_skel 2026-12-03), retail 0x4144ff, 89 B
F(this)->curHerc->rotMin = atof(argv[1]) * kDegToRad;
F(this)->curHerc->rotSlow = atof(argv[2]) * kDegToRad;
F(this)->curHerc->rotFast = atof(argv[3]) * kDegToRad - F(this)->curHerc->rotSlow;   // maxRVFast stored as the difference
break;
