// written (dc_skel 2026-12-03), retail 0x413fe4, 84 B
F(this)->curWeapon->useAmmo = 0;
F(this)->curWeapon->projectileId = atoi(argv[1]);
F(this)->curWeapon->chargeTime = atof(argv[2]);
F(this)->curWeapon->chargeRate = atof(argv[3]);
break;
