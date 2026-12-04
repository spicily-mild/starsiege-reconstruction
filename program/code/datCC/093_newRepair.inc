// written (dc06 2026-12-03), retail 0x417522, 150 B. newRepair(id, <0xb4>, <0xb8>): GUESS argument meanings 0.3 (RepairModDefinition f0b4/f0b8).
// STAND-IN: setComponentDefinition 0x4192dc (compType_p2.cpp, real parameter ComponentHead *) declared with void * here; third argument = the plugin's dword +4 (what retail passes in ecx).
{
   extern void setComponentDefinition(int id, void *rec, int unused);   // STAND-IN decl (0x4192dc)
   struct MountViewDC06 { int id; unsigned type; char pad08[0xb4 - 8]; float f0b4, f0b8; };   // STAND-IN view of RepairModDefinition (mountable_p.h is not included by standins.h: HEADER REQUEST)
   int n = atoi(argv[1]);
   MountViewDC06 *r = (MountViewDC06 *)(void *)findRepairModDefinition(n);
   r->id = n;
   r->type = 0x1000;
   r->f0b4 = atof(argv[3]);
   r->f0b8 = atof(argv[4]);
   setComponentDefinition(n, r, *(int *)((char *)this + 4));
   this->curMountable = r;
}
break;
