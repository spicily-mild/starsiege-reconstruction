#!/usr/bin/env python3
"""dc_skel 2026-12-03: writes the case bodies that are written for real into recon/program/code/datCC/NNN_name.inc (kept as the record of
what was written; the .inc files are the source, edit them directly afterwards). usage (repo root): python3 -I recon/program/tools_dc_skel/write_cases.py"""
import os, glob
D = os.path.dirname(os.path.abspath(__file__)) + '/../code/datCC/'
def put(order, body):
    f = glob.glob(D + '%03d_*.inc' % order)[0]
    hdr = open(f).readline()
    if 'stub:' not in hdr:
        return
    open(f, 'w').write('// written (dc_skel 2026-12-03), retail %s' % hdr.split('retail ')[1].replace('\n', '') + '\n' + body)
def xyz(f, names, k=None, last=None):
    pass
def setf(obj, fields, kinds):
    out = ''
    for i, (fld, kd) in enumerate(zip(fields, kinds)):
        out += '%s->%s = %s;\n' % (obj, fld, kd.replace('@', 'argv[%d]' % (i + 1)))
    return out
A = 'atof(@)'; AK = 'atof(@) * kDegToRad'; I = 'atoi(@)'
sal = lambda fn, bad, usage, inv, w: '''if (!gFlag_74d85c)
{
   con->printf("%s");
   break;
}
if (argc != 3)
{
   echoCall(argc, argv);
   con->printf("%s");
   break;
}
gSaveGame.campaign->%s.%s(atoi(argv[1]), atoi(argv[2]));
break;
''' % (bad, usage, inv, fn)
put(10, 'if (gMissionBriefInfo)\n   return gMissionBriefInfo->planet;   // MissionBriefInfo +0x10 (missionBriefInfo_p.h)\nbreak;\n')
put(11, sal('addA', 'AddWeaponToSalvage: no save game loaded', 'AddWeaponToPlanetSalvage(weapon, amount)', 'extraInventory1', 0))
put(12, sal('addB', 'AddComponentToPlanetSalvage: no save game loaded', 'AddComponentToSalvage(component, amount)', 'extraInventory1', 0))
put(13, sal('addA', 'AddWeaponToStashSalvage: no save game loaded', 'AddWeaponToStashSalvage(weapon, amount)', 'extraInventory2', 0))
put(14, sal('addB', 'AddComponentToStashSalvage: no save game loaded', 'AddComponentToStashSalvage(component, amount)', 'extraInventory2', 0))
put(15, '{\n   for (int i = 1; i < argc; i++)\n      F(this)->curVehicle->defaultWeapons[i - 1] = atoi(argv[i]);\n}\nbreak;\n')
put(16, '{\n   for (int i = 1; i < argc; i++)\n      F(this)->curVehicle->defaultMountables[i - 1] = atoi(argv[i]);\n}\nbreak;\n')
put(28, '''if (argc != 4)
{
   con->printf("Give me all arguments dave.");
   break;
}
if (!F(this)->curWeapon)
{
   con->printf("must do newWeapon first");
   break;
}
''' + setf('F(this)->curWeapon', ['techLevel', 'combatValue', 'mass'], [I, A, A]) + 'break;\n')
put(32, 'F(this)->curWeapon->useAmmo = 1;\n' + setf('F(this)->curWeapon', ['projectileId', 'maxAmmo', 'startAmmo', 'roundsPerVolley'], [I] * 4) + 'break;\n')
put(33, 'F(this)->curWeapon->useAmmo = 0;\n' + setf('F(this)->curWeapon', ['projectileId', 'chargeTime', 'chargeRate'], [I, A, A]) + 'break;\n')
put(37, setf('F(this)->curHerc', ['rotMin', 'rotSlow'], [AK, AK]) + 'F(this)->curHerc->rotFast = atof(argv[3]) * kDegToRad - F(this)->curHerc->rotSlow;   // maxRVFast stored as the difference\nbreak;\n')
put(38, setf('F(this)->curHerc', ['animA', 'animB', 'animC', 'animD'], [A, A, A, AK]) + 'break;\n')
put(39, 'F(this)->curHerc->footprint = atoi(argv[1]);\nbreak;\n')
put(40, setf('F(this)->curHerc', ['cpitX', 'cpitY', 'cpitZ'], [A] * 3) + 'break;\n')
put(41, setf('F(this)->curHerc', ['collX', 'collY', 'collZ', 'collRad'], [A] * 4) + 'break;\n')
FIERY = "(argv[%d][0] == 't' || argv[%d][0] == 'T' || argv[%d][0] == '1')"
put(45, '''if (!F(this)->curVehicle)
{
   con->printf("no vehicle defined");
   break;
}
if (argc != 3)
{
   con->printf("droneExplosion allwaysFieryDeath_t/f extraExplosionImpulse");
   break;
}
F(this)->curVehicle->alwaysFiery = %s;
F(this)->curVehicle->explosionImpulse = atof(argv[2]);
break;
''' % (FIERY % (1, 1, 1)))
put(46, '''if (!F(this)->curVehicle)
{
   con->printf("no vehicle defined");
   break;
}
{
   bool pilotable = true;
   if (argc > 1)
      pilotable = %s;
   F(this)->curVehicle->pilotable = pilotable;
}
break;
''' % (FIERY % (1, 1, 1)))
put(49, setf('F(this)->curTank', ['rotMin', 'rotSlow'], [AK, AK]) + 'F(this)->curTank->rotFast = atof(argv[3]) * kDegToRad - F(this)->curTank->rotSlow;\nF(this)->curTank->rotW = atof(argv[4]) * kDegToRad;\nbreak;\n')
put(50, setf('F(this)->curTank', ['cpitX', 'cpitY', 'cpitZ'], [A] * 3) + 'break;\n')
put(51, setf('F(this)->curTank', ['collX', 'collY', 'collZ', 'collRad'], [A] * 4) + 'break;\n')
put(52, setf('F(this)->curTank', ['animA', 'animB'], [A, A]) + 'break;\n')
put(53, '''F(this)->curTank->sound = atoi(argv[1]);
if (argc > 2)
   F(this)->curTank->soundFlag = !(argv[2][0] == '0' || argv[2][0] == 'f' || argv[2][0] == 'F');
break;
''')
put(54, 'F(this)->curTank->slide = atof(argv[1]);\nbreak;\n')
put(56, 'F(this)->curVehicle->artillery = true;\nbreak;\n')
put(60, setf('F(this)->curFlyer', ['rotA', 'rotB', 'rotC'], [AK] * 3) + 'break;\n')
put(61, setf('F(this)->curFlyer', ['cpitX', 'cpitY', 'cpitZ'], [A] * 3) + 'break;\n')
put(62, setf('F(this)->curFlyer', ['collX', 'collY', 'collZ', 'collExtra'], [A] * 4) + 'break;\n')
put(64, '''{
   int i = atoi(argv[1]);
   if (i < 4 && argc == 5)
   {
      F(this)->curFlyer->exhaust[i].x = atof(argv[2]);
      F(this)->curFlyer->exhaust[i].y = atof(argv[3]);
      F(this)->curFlyer->exhaust[i].z = atof(argv[4]);
   }
}
break;
''')
put(68, 'F(this)->curVehicle->translucentCockpit = true;\nbreak;\n')
put(71, 'F(this)->curHardPoint->damage = atof(argv[1]);\nbreak;\n')
put(72, 'F(this)->curHardPoint->special = atoi(argv[1]);\nbreak;\n')
put(77, '''{
   int i = F(this)->curArmor->specialCount++;
   F(this)->curArmor->special[i].id = atoi(argv[1]);
   F(this)->curArmor->special[i].f0 = atof(argv[2]);
   F(this)->curArmor->special[i].f1 = atof(argv[3]);
}
break;
''')
