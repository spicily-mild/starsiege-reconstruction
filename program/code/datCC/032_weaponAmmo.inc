// written (dc_skel 2026-12-03), retail 0x413f59, 139 B
F(this)->curWeapon->useAmmo = 1;
F(this)->curWeapon->projectileId = atoi(argv[1]);
F(this)->curWeapon->maxAmmo = atoi(argv[2]);
F(this)->curWeapon->startAmmo = atoi(argv[3]);
F(this)->curWeapon->roundsPerVolley = atoi(argv[4]);
break;
