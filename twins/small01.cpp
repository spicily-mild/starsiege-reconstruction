// Small-function job small01 (retail 1.000, 0x4d6444-0x4d6f60). No twin source: written from the Ghidra decompilation.
// Class and member names are guesses (SimGui::GuiProfilePack). Base SimGui::ArrayCtrl is a stub: vptr, the secondary
// vtable at +0x6c, the manager at +0x44, padding to 0x184 (layout from tribes/darkstar/SimGui/inc/simGuiArrayCtrl.h).
// Virtual slot numbers follow the retail vtable (slot = offset / 4).

struct Point2I { int x; int y; };
struct SimStream {
   virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
   virtual void write(int n, void *p);   // slot 6 (0x18)
   virtual void read(int n, void *p);    // slot 7 (0x1c)
};
struct ResData { int *items; int a; int hasIndex; char _p[0x10]; int type; };   // +0 items, +8 hasIndex, +0x1c type
struct SimRes { char _p[0x14]; ResData *data; char _q[0x28]; void *mgr; int refs; };  // +0x14 data, +0x40 mgr, +0x44 refs
struct Entry { char _p[0x30]; unsigned flags; };                                   // +0x30 flags
struct GPCell { int id; SimRes *res; };                                            // +0 id, +4 res
struct CellVec { int count; int cap; int _pad; GPCell **data; };                  // +0 count, +4 cap, +0xc data
struct FindDataA { int attr; char _t[0x10]; char _s[0x10]; char _w[0x10]; int szHi; int szLo; int r0; int r1; char cFileName[260]; char cAlt[14]; };

typedef void (__fastcall *SecFn2)(void *self, void *a, void *b, int c);
typedef void (__fastcall *SecFn3)(void *self, void *a, int b);
typedef void (__fastcall *SecFn5)(void *self, int obj, void *pt, int k);
typedef void (__fastcall *SecFn7)(void *self, int obj, void *a, int b, void *c);
#define SEC(sfc, n) (((void **)*(void **)((char *)(sfc) + 4))[n])

extern char DAT_0074f4c4;      // string table global
extern int PTR_FUN_006d5f2c;   // secondary vtable of GuiProfilePack

int __fastcall StringTable__insert(void *table, const char *s, int flags);
char __fastcall Control__onAdd(void *self);
void __fastcall Control__setUpdate(void *self);
void __fastcall ResourceManager__unlock(void *mgr, void *res, int flags);
SimRes *__fastcall SimResource__loadByTag(void *mgr, int tag, int flags);
SimRes *__fastcall SimResource__loadByName(void *mgr, const char *name, int flags);
int __fastcall FUN_00648254(void *arr, int idx);
void __fastcall FUN_004d6ec8(void *count, int n);
void __fastcall FUN_004d6e7c(void *vec, int flags);
GPCell *FUN_00448474(void);
void __fastcall FUN_00448508(void *p);
void __fastcall FUN_005bd100(void *self, int idx, int b, int x, int y);
void __fastcall FUN_005bd024(void *self, void *s, int a, int b);
void __fastcall FUN_005bcf1c(void *self, void *s);
void __fastcall FUN_005bcfc8(void *self, void *s, int a, int b);
void __fastcall FUN_005bda6c(void *self);
void __fastcall FUN_005bd190_p(void *self, int a, int b, int c, int d);
void FUN_005bd190_v(void);
void __fastcall ActiveCtrl__inspectWrite(void *self, void *s);
void __fastcall FUN_00591e98(void *s, int a, int b, void *c, int d);
void __fastcall FUN_00592090(void *s, int a, int b, void *c, int d);
void FUN_006b150c(void);
void *__stdcall FindFirstFileA(const char *name, FindDataA *fd);
int __stdcall FindNextFileA(void *h, FindDataA *fd);
int __stdcall FindClose(void *h);
int __cdecl sprintf(char *buf, const char *fmt, ...);

// Stand-in for SimGui::ArrayCtrl (primary part). Slots 7, 13, 52, 62, 100-106 are the ones this file uses.
struct ArrayCtrlBase {
   virtual void v0();
   virtual void v1();
   virtual void v2();
   virtual void v3();
   virtual void v4();
   virtual void v5();
   virtual void v6();
   virtual ~ArrayCtrlBase();
   virtual void v8();
   virtual void v9();
   virtual void v10();
   virtual void v11();
   virtual void v12();
   virtual int onAdd();
   virtual void v14();
   virtual void v15();
   virtual void v16();
   virtual void v17();
   virtual void v18();
   virtual void v19();
   virtual void v20();
   virtual void v21();
   virtual void v22();
   virtual void v23();
   virtual void v24();
   virtual void v25();
   virtual void v26();
   virtual void v27();
   virtual void v28();
   virtual void v29();
   virtual void v30();
   virtual void v31();
   virtual void v32();
   virtual void v33();
   virtual void v34();
   virtual void v35();
   virtual void v36();
   virtual void v37();
   virtual void v38();
   virtual void v39();
   virtual void v40();
   virtual void v41();
   virtual void v42();
   virtual void v43();
   virtual void v44();
   virtual void v45();
   virtual void v46();
   virtual void v47();
   virtual void v48();
   virtual void v49();
   virtual void v50();
   virtual void v51();
   virtual void onSelectionChanged();
   virtual void v53();
   virtual void v54();
   virtual void v55();
   virtual void v56();
   virtual void v57();
   virtual void v58();
   virtual void v59();
   virtual void v60();
   virtual void v61();
   virtual void setCellEx(int a, int b, int c, int d);
   virtual void v63();
   virtual void v64();
   virtual void v65();
   virtual void v66();
   virtual void v67();
   virtual void v68();
   virtual void v69();
   virtual void v70();
   virtual void v71();
   virtual void v72();
   virtual void v73();
   virtual void v74();
   virtual void v75();
   virtual void v76();
   virtual void v77();
   virtual void v78();
   virtual void v79();
   virtual void v80();
   virtual void v81();
   virtual void v82();
   virtual void v83();
   virtual void v84();
   virtual void v85();
   virtual void v86();
   virtual void v87();
   virtual void v88();
   virtual void v89();
   virtual void v90();
   virtual void v91();
   virtual void v92();
   virtual void v93();
   virtual void v94();
   virtual void v95();
   virtual void v96();
   virtual void v97();
   virtual void v98();
   virtual void v99();
   virtual void onMouseMove(int ev);
   virtual bool cellSelected(int a, int b, int x, int y);
   virtual void onRenderCell(void *sfc, char sel, int p4, int p5, int p6, int p7, int p8);
   virtual void inspectRead(void *s);
   virtual void inspectWrite(void *s);
   virtual void read(SimStream *s, int a, int b);
   virtual void write(SimStream *s, int a, int b);
   virtual void v107();
   virtual void v108();
   virtual void v109();
   virtual void v110();
   virtual void v111();
   virtual void v112();
   virtual void v113();
   virtual void v114();
   virtual void v115();
   virtual void v116();
   virtual void v117();
   virtual void v118();
   virtual void v119();
   virtual void v120();
   virtual void v121();
   virtual void v122();
   virtual void v123();
   virtual void v124();
   virtual void v125();
   virtual void v126();
   virtual void v127();
   char _p0[0x40];
   void *resMgr;          // +0x44
   char _p1[0x6c - 0x48];
   void *secVt;           // +0x6c secondary vtable
   char _p2[0x184 - 0x70];
};

// ---- SimGui::GuiProfilePack (512 B)
struct GuiProfilePack : ArrayCtrlBase {
   int hoverRes;          // +0x184  (onMouseMove result)
   char _a[0x1ad - 0x188];
   char hoverFlag;        // +0x1ad
   char _b[0x1b0 - 0x1ae];
   unsigned hoverValue;   // +0x1b0
   char _c[0x1c4 - 0x1b4];
   int cols;              // +0x1c4  cells per row
   int rows;              // +0x1c8
   int cellW;             // +0x1cc
   int cellH;             // +0x1d0
   int selCol;            // +0x1d4
   int selRow;            // +0x1d8
   char _d[0x1e4 - 0x1dc];
   SimRes *bgRes;         // +0x1e4  loaded tag resource (0x29827)
   CellVec cells;         // +0x1e8  cell list (count, cap, data)
   char mode;             // +0x1f8  1 after loadSet
   char _e[3];
   int profile;           // +0x1fc  profile index (0 faces, 1 logos)

   ~GuiProfilePack();     // slot 7
   int onAdd();           // slot 13
   void clearCells();
   void loadSet(int idx);
   void setMode(char m);
   void selectCellByName(const char *name);
   int selectedTag();
   void onMouseMove(int ev);
   bool cellSelected(int a, int b, int x, int y);
   void onRenderCell(void *param_2, char param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
   void inspectRead(void *s);
   void inspectWrite(void *s);
   void read(SimStream *s, int a, int b);
   void write(SimStream *s, int a, int b);
};

// 0x4d6444 slot 7: dtor (deleting form from the compiler)
GuiProfilePack::~GuiProfilePack()
{
   secVt = (void *)&PTR_FUN_006d5f2c;
   FUN_004d6e7c(&cells, 2);
   if (bgRes != 0) {
      ResourceManager__unlock(bgRes->mgr, bgRes, 0);
      bgRes = 0;
   }
}

// 0x4d64a8 slot 13
int GuiProfilePack::onAdd()
{
   char ok = Control__onAdd(this);
   if (ok == 0) {
      return 0;
   }
   SimRes *newRes = SimResource__loadByTag(resMgr, 0x29827, 1);
   int iVar5 = 0;
   SimRes *old = bgRes;
   if (old != 0) {
      ResourceManager__unlock(old->mgr, old, 0);
   }
   bgRes = newRes;
   do {
      ResData *piVar1 = bgRes->data;
      int iVar4;
      if (piVar1->hasIndex == 0) {
         iVar4 = piVar1->items[iVar5];
      } else {
         iVar4 = FUN_00648254(piVar1, iVar5);
         if (iVar4 == -1) {
            iVar4 = 0;
         } else {
            iVar4 = piVar1->items[iVar4];
         }
      }
      ((Entry *)iVar4)->flags = ((Entry *)iVar4)->flags | 1;
      iVar5 = iVar5 + 1;
   } while (iVar5 < 3);
   loadSet(profile);
   return 1;
}

// 0x4d6564 (called from loadSet)
void GuiProfilePack::clearCells()
{
   int i;
   for (i = 0; i < cells.count; i = i + 1) {
      GPCell *c = cells.data[i];
      if (c != 0) {
         if (c->res != 0) {
            ResourceManager__unlock(c->res->mgr, c->res, 0);
            c->res = 0;
         }
         FUN_00448508(c);
      }
   }
   cells.count = 0;
}

// 0x4d65b8 (FUN_004d65b8): load the face or logo set
void GuiProfilePack::loadSet(int idx)
{
   char *lpFileName = 0;
   char *pcVar8 = 0;
   char local_250[256];
   FindDataA local_150;
   void *hFindFile;
   GPCell *puVar3;
   int iVar4;
   int iVar7;
   int BVar6;
   bool bVar2;
   unsigned uVar5;

   profile = idx;
   mode = 1;
   iVar7 = profile - 1;
   if (profile == 0) {
      lpFileName = "faces\\*.bmp";
      cellW = 0x6c;
      cellH = 0x6c;
      cols = 2;
      pcVar8 = "faces\\";
   } else if (iVar7 == 0) {
      lpFileName = "logos\\*.bmp";
      cellW = 0x36;
      cellH = 0x36;
      cols = 4;
      pcVar8 = "logos\\";
   }
   clearCells();
   hFindFile = FindFirstFileA(lpFileName, &local_150);
   if (hFindFile != (void *)0xffffffff) {
      do {
         sprintf(local_250, "%s%s", pcVar8, local_150.cFileName);
         puVar3 = FUN_00448474();
         if (puVar3 != 0) {
            puVar3->res = 0;
         }
         iVar4 = (int)SimResource__loadByName(resMgr, local_250, 1);
         iVar7 = (int)puVar3->res;
         if (iVar7 != 0) {
            ResourceManager__unlock(((SimRes *)iVar7)->mgr, (void *)iVar7, 0);
         }
         puVar3->res = (SimRes *)iVar4;
         if ((puVar3->res == 0) || (puVar3->res->data == 0)) {
            bVar2 = false;
         } else {
            bVar2 = true;
         }
         if ((bVar2) && (puVar3->res->data->type == 8)) {
            uVar5 = StringTable__insert(&DAT_0074f4c4, local_250, 0);
            puVar3->id = uVar5;
            cells.count = cells.count + 1;
            if (cells.cap < cells.count) {
               FUN_004d6ec8(&cells, cells.count);
            }
            cells.data[cells.count - 1] = puVar3;
         }
         BVar6 = FindNextFileA(hFindFile, &local_150);
      } while (BVar6 != 0);
      FindClose(hFindFile);
   }
   FUN_006b150c();
   rows = cells.count / cols;
   iVar7 = cells.count % cols;
   if (iVar7 != 0) {
      rows = rows + 1;
   }
   if (cells.count == 0) {
      FUN_005bd190_p(this, iVar7, 0, -1, -1);
   } else {
      FUN_005bd190_p(this, 0, cells.count, 0, 0);
   }
}

// 0x4d67cc
void GuiProfilePack::setMode(char m)
{
   if (m != mode) {
      mode = m;
      int iVar4 = cells.count / 2;
      int iVar3 = 0;
      if (0 < iVar4) {
         do {
            GPCell **iVar1 = cells.data;
            GPCell *uVar2 = iVar1[iVar3];
            iVar1[iVar3] = iVar1[cells.count - iVar3 - 1];
            iVar1[cells.count - iVar3 - 1] = uVar2;
            iVar3 = iVar3 + 1;
         } while (iVar3 < iVar4);
      }
      if (cells.count == 0) {
         FUN_005bd190_v();
      } else {
         FUN_005bd190_v();
      }
   }
}

// 0x4d6888
void GuiProfilePack::selectCellByName(const char *name)
{
   int iVar1 = StringTable__insert(&DAT_0074f4c4, name, 0);
   int iVar2 = 0;
   while (true) {
      if (cells.count <= iVar2) {
         return;
      }
      if (iVar1 == cells.data[iVar2]->id) {
         break;
      }
      iVar2 = iVar2 + 1;
   }
   int cc = cols;
   setCellEx(iVar2 % cc, *(int *)this, iVar2 % cc, iVar2 / cc);
}

// 0x4d68e8
int GuiProfilePack::selectedTag()
{
   if ((selCol < 0) || (selRow < 0)) {
      return 0;
   }
   int iVar1 = selRow * cols + selCol;
   if (iVar1 < cells.count) {
      return cells.data[iVar1]->id;
   }
   return 0;
}

// 0x4d6928 slot cellSelected
bool GuiProfilePack::cellSelected(int a, int b, int x, int y)
{
   int iVar2 = y * cols + x;
   int iVar1 = cells.count;
   if (iVar2 < iVar1) {
      FUN_005bd100(this, iVar2, b, x, y);
      onSelectionChanged();
      Control__setUpdate(this);
   }
   return iVar2 < iVar1;
}

// 0x4d6860 slot onMouseMove
void GuiProfilePack::onMouseMove(int ev)
{
   FUN_005bda6c(this);
   hoverRes = hoverFlag != 0 ? hoverValue : 0;
}

// 0x4d6c5c
void GuiProfilePack::inspectWrite(void *s)
{
   int buf[2];
   ActiveCtrl__inspectWrite(this, s);
   buf[1] = profile;
   buf[0] = 0;
   FUN_00591e98(s, 3, 0x10c8fd, buf, 8);
}

// 0x4d6c9c
void GuiProfilePack::inspectRead(void *s)
{
   int buf[2];
   FUN_005bcf1c(this, s);
   FUN_00592090(s, 3, 0x10c8fd, buf, 8);
   profile = buf[1];
   loadSet(profile);
}

// 0x4d6ce8
void GuiProfilePack::read(SimStream *s, int a, int b)
{
   int local_10;
   char local_c[4];
   int local_8 = a;
   s->read(4, local_c);
   s->read(4, local_c);
   s->read(4, local_c);
   s->read(4, local_c);
   s->read(4, local_c);
   s->read(4, local_c);
   s->read(4, local_c);
   s->read(4, local_c);
   s->read(4, &local_10);
   profile = local_10;
   FUN_005bd024(this, s, local_8, b);
}

// 0x4d6da4
void GuiProfilePack::write(SimStream *s, int a, int b)
{
   int local_10 = 0;
   int local_c = a;
   s->write(4, &local_10);
   int local_14 = 0;
   s->write(4, &local_14);
   int local_18 = 0;
   s->write(4, &local_18);
   int local_1c = 0;
   s->write(4, &local_1c);
   int local_20 = 0;
   s->write(4, &local_20);
   int local_24 = 0;
   s->write(4, &local_24);
   int local_28 = 0;
   s->write(4, &local_28);
   int local_2c = 0;
   s->write(4, &local_2c);
   int local_30 = profile;
   s->write(4, &local_30);
   FUN_005bcfc8(this, s, local_c, b);
}

// 0x4d6980 slot onRenderCell (locals named after the decompilation)
void GuiProfilePack::onRenderCell(void *param_2, char param_3, int param_4, int param_5, int param_6, int param_7, int param_8)
{
   ResData *piVar1;
   int uVar2;
   int iVar3;
   int local_a4;
   int local_a0;
   int local_9c;
   int local_98;
   int local_94;
   int local_90;
   int local_8c;
   int local_88;
   int local_84;
   int local_80;
   int local_7c;
   int local_78;
   int local_74;
   int local_70;
   int local_6c;
   int local_68;
   int local_64;
   int local_60;
   int local_5c;
   int local_58;
   int local_54;
   int local_50;
   int local_4c;
   int local_48;
   int local_44;
   int local_40;
   int local_3c;
   int local_38;
   int local_34;
   int local_30;
   int local_2c;
   int local_28;
   int local_24;
   int local_20;
   int local_1c;
   int local_18;
   int local_14;
   int local_10;
   char local_9;
   int local_8;

   param_5 = param_6 * cols + param_5;
   if (param_5 < cells.count) {
      local_10 = (int)cells.data[param_5]->res;
      if (local_10 != 0) {
         ((SimRes *)local_10)->refs = ((SimRes *)local_10)->refs + 1;
      }
      local_18 = param_7 + 2;
      local_14 = param_8 + 1;
      local_20 = cellW - 3;
      local_1c = cellH - 3;
      if (local_10 == 0) {
         uVar2 = 0;
      } else {
         uVar2 = (int)((SimRes *)local_10)->data;
      }
      local_9 = param_3;
      local_8 = (int)param_2;
      ((SecFn7)SEC(param_2, 7))(param_2, uVar2, &local_18, 0, &local_20);
      iVar3 = 2;
      piVar1 = bgRes->data;
      if (local_9 == 0) {
         iVar3 = 1;
      }
      if (piVar1->hasIndex == 0) {
         iVar3 = piVar1->items[iVar3];
      } else {
         local_24 = FUN_00648254(piVar1, iVar3);
         if (local_24 == -1) {
            iVar3 = 0;
         } else {
            iVar3 = piVar1->items[local_24];
         }
      }
      local_28 = 0xec;
      if (local_9 == 0) {
         local_28 = 0xee;
      }
      local_a4 = param_7 + 1;
      local_9c = param_7 + cellW - 3;
      local_98 = param_8 + cellH - 2;
      local_a0 = param_8;
      local_2c = local_98;
      ((SecFn3)SEC(param_2, 3))(param_2, &local_a4, local_28);
      local_34 = param_7;
      local_30 = param_8 + 3;
      local_3c = param_7;
      local_38 = param_8 + cellH - 3;
      ((SecFn2)SEC(param_2, 2))(param_2, &local_34, &local_3c, local_28);
      local_44 = param_7 + cellW - 2;
      local_40 = param_8 + 3;
      local_50 = param_7 + cellW - 2;
      local_4c = param_8 + cellH - 3;
      local_54 = local_28;
      local_48 = local_4c;
      ((SecFn2)SEC(param_2, 2))(param_2, &local_44, &local_50, local_28);
      local_58 = iVar3;
      ((SecFn5)SEC(param_2, 5))(param_2, iVar3, &param_7, 0);
      local_6c = (param_7 + cellW - 1) - *(int *)(iVar3 + 0x10);
      local_64 = param_8;
      local_68 = param_8;
      local_60 = local_6c;
      local_5c = iVar3;
      ((SecFn5)SEC(param_2, 5))(param_2, iVar3, &local_6c, 1);
      local_74 = param_7;
      local_7c = (param_8 + cellH - 1) - *(int *)(iVar3 + 0x14);
      local_80 = param_7;
      local_78 = local_7c;
      local_70 = iVar3;
      ((SecFn5)SEC(param_2, 5))(param_2, iVar3, &local_80, 2);
      local_94 = (param_7 + cellW - 1) - *(int *)(iVar3 + 0x10);
      local_90 = (param_8 + cellH - 1) - *(int *)(iVar3 + 0x14);
      local_8c = local_90;
      local_88 = local_94;
      local_84 = iVar3;
      ((SecFn5)SEC(param_2, 5))(param_2, iVar3, &local_94, 3);
      if (local_10 != 0) {
         ResourceManager__unlock(((SimRes *)local_10)->mgr, (void *)local_10, 0);
      }
   }
}

// ---- end of small01 targets
