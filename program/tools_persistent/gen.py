# generator for recon/include/persistent_p.h and recon/program/code/persistent.cpp (run: python3 -I gen.py)
# spec per class: name, size, kind of dtor (inline|ext), extras
order = "Host Join Splash Options MainMenu Play Dedicated WaitRoom RecPlayer SPMain Intro Loading VehLab VehDepot Omniweb Profile SaveLoad Recruit Debrief SmkCin MapView InputConfig Training IRC Scramble TheTeam Tutorial".split()
size = dict(Host=0x5c, Join=336, Splash=0x5c, Options=0x5c, MainMenu=0x74, Play=0x60, Dedicated=0x5c, WaitRoom=0x8c, RecPlayer=0x6c,
            SPMain=0x70, Intro=0x60, Loading=0x5c, VehLab=0x5c, VehDepot=0x5c, Omniweb=0x5c, Profile=0x5c, SaveLoad=0x94, Recruit=0x7c,
            Debrief=0x6a54, SmkCin=0x60, MapView=0x6c, InputConfig=0x12c, Training=0x6c, IRC=0xb4, Scramble=0x70, TheTeam=0x70, Tutorial=0x60)
ext_dtor = {"Profile", "Recruit", "IRC"}           # dtor in its own file
inline_ctor = {"Splash", "MainMenu", "Dedicated", "Intro", "Loading", "SmkCin", "Scramble", "TheTeam", "Tutorial"}
# members (offset order), replacing the plain pad
members = {
 "Join": [(0x58, "void *canvas;"), (0x5c, "int kind;"), (0x60, "AddressBook book;"), (0x90, "int editMode;"), (0x94, "bool flags[3];"),
          (0x98, "ESCSDelegate::GameInfo info;")],
 "Debrief": [(0x58, "char head[12];"), (0x64, "SaveGame::Inventory inv0;"), (0x1594, "SaveGame::Inventory inv1;"), (0x2ac4, "SaveGame::Inventory inv2;"), (0x3ff4, "SaveGame::Inventory inv3;"), (0x5524, "SaveGame::Inventory inv4;")],   # five separate members (typeinfo lists five entries; names GUESS)
 "Training": [(0x58, "int p58;"), (0x5c, "Vector<TrainingMission *> missions;"), (0x6c, "")],
 "TheTeam": [(0x58, "int p58;"), (0x5c, "Vector<const char *> list;"), (0x6c, "")],   # element type: the inline dtor calls 0x4233d0, which the passing relink's map names Vector<const char*>::~Vector (Vector<long> is 0x40d240; 2026-11-27, 88th)
 "SPMain": [(0x58, "char p58[8];"), (0x60, "Resource<GFXPalette> res;"), (0x64, "char p64[8];"), (0x6c, "bool flag6c;"), (0x6d, "")],   # flag6c: ScrambleDelegate's inline ctor sets it (retail 0x52e8db); Scramble's size is SPMain's 0x70, so it is SPMain's member (name GUESS)
 "Scramble": [],
 "SmkCin": [(0x58, "int p58;"), (0x5c, "bool flag;"), (0x5d, "")],
 "Intro": [(0x58, "int p58;"), (0x5c, "bool flag;"), (0x5d, "")],
 "InputConfig": [(0x58, "void *canvas;"), (0x5c, "short page;"), (0x60, "SimActionMap::Node node;"), (0xd4, "SimInputEvent saved;"),
                 (0x104, "void *def;"), (0x108, "Vector<SimInputEvent> pending;"), (0x118, "")],
}
# virtual overrides per class (only needed for the classes whose vtable is emitted here, but harmless for the others)
virt = {
 "Tutorial": "onAdd onNewContentControl onMessage".split(), "TheTeam": "onAdd onNewContentControl onMessage".split(),
 "Splash": "onAdd onNewContentControl onMessage onKeyDown".split(), "Dedicated": "onAdd onDialogPop onMessage".split(),
 "MainMenu": "processEvent onAdd preRender onNewContentControl onMessage".split(),
 "Loading": "onAdd preRender onNewContentControl onMessage".split(), "Intro": "onAdd preRender onNewContentControl onMessage onKeyDown".split(),
 "SmkCin": "onAdd preRender onNewContentControl onMessage onKeyDown".split(),
 "SPMain": "onAdd preRender onLoseDelegation onGainDelegation onDialogPush onDialogPop onNewContentControl onMessage".split(),
}
decl = {
 "onAdd": "bool onAdd();", "onRemove": "void onRemove();", "preRender": "void preRender();", "onLoseDelegation": "void onLoseDelegation();",
 "onGainDelegation": "void onGainDelegation();", "onDialogPush": "void onDialogPush(Control *oldTopGui, Control *dialogGui, Int32 message);",
 "onDialogPop": "Int32 onDialogPop(Control *dialogGui, Int32 message);", "onNewContentControl": "void onNewContentControl(Control *oldGui, Control *newGui);",
 "onMessage": "DWORD onMessage(SimObject *sender, DWORD msg);", "processEvent": "bool processEvent(const SimEvent *event);", "onKeyDown": "void onKeyDown(const Event &event);",   # was vfunc_33: retail thunks 0x530188/0x5301a8/0x5301c0 sit in the Responder onKeyDown slot (88th)
}
def cls(n):
    s = size[n]; L = []
    base = "SPMainDelegate" if n == "Scramble" else "Delegate"
    L.append("class %sDelegate : public %s\n{\npublic:" % (n, base))
    if n == "Scramble":
        L.append("   // no members: size 0x70 = SPMainDelegate; the inline constructor (retail 0x52e8b8) sets SPMainDelegate::flag6c = 1")
        L.append("   ScrambleDelegate() { flag6c = 1; }")
    else:
        off = 0x58; ms = members.get(n)
        if ms is None:
            if s > off: L.append("   char body[0x%x];   // +0x%x: members unknown (size from the `new` of retail's create())" % (s - off, off))
        else:
            for o, t in ms:
                if t: L.append("   " + t + "   // +0x%x" % o)
                off = o
                # advance past the member by hand via next entry
            # tail pad handled by explicit sentinel entry (t == "") marking the member end
            if ms[-1][1] == "" and s > ms[-1][0]: L.append("   char pad%x[0x%x];" % (ms[-1][0], s - ms[-1][0]))
            elif ms[-1][1] != "": pass
    if n not in ext_dtor or True:
        L.append("   %sDelegate();" % n if n not in inline_ctor else "")
    if n not in inline_ctor:
        L.append("   virtual bool onAdd();   // slot 13: the first out-of-line virtual (the key function) is elsewhere, so the vtable is not emitted here")
    L.append("   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5")
    if n == "SmkCin": L.append("   SmkCinDelegate() { flag = false; }   // retail's inline constructor in create() 0x52ec7c clears +0x5c (2026-11-27, 88th)")
    if n == "Intro": L.append("   IntroDelegate() { flag = false; }   // retail's inline constructor in create() 0x52f364 clears +0x5c (2026-11-27, 88th)")
    # SPMain slot 32 (retail 0x53f828, was "vfunc_32" in vtables.txt) is onMessage: Delegate has slots 0-31 and every delegate declares onMessage new (88th)
    if n in ext_dtor: L.append("   virtual ~%sDelegate();   // slot 7, defined in its own file" % n)
    else: L.append("   // no declared destructor (slot 7 is the implicit one): retail's inline deleting dtors 0x52e034.. do not reset the vptrs, a declared {} does (2026-11-27, 88th)")
    for v in virt.get(n, []) if n in inline_ctor else [x for x in virt.get(n, []) if x != "onAdd"] if n == "SPMain" else []:   # SPMain: Scramble's vtable (emitted here) inherits these overrides (88th)
        d = decl[v]; L.append("   " + (d if d.startswith("virtual") else "virtual " + d))
    L.append("};")
    return "\n".join(x for x in L if x != "")
hdr = open("/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_persistent/hdr_top.txt").read()
out = hdr + "\nnamespace SimGui\n{\n" + "\n\n".join(cls(n) for n in order) + "\n};\n\n#endif\n"
open("/home/olli/claude/transfer/linux_kit/starsiege/recon/include/persistent_p.h", "w").write(out)
tags = open("/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_persistent/tags.txt").read().split()
src = ["// Reconstruction (retail 1.000), Starsiege-only: the delegates' persistence block (see persistent_p.h for bounds and evidence).",
       '#include "persistent_p.h"', "", "namespace SimGui", "{"]
for n in order:
    tg = tags[order.index(n)]
    src.append("Persistent::TaggedClass<%sDelegate> t%s(FOURCC('%s','%s','%s','%s'));" % (n, n, tg[0], tg[1], tg[2], tg[3]))
    src.append("Persistent::AbstractTaggedClass *%sDelegate::getClass() { return &t%s; }" % (n, n))
src.append("};")
open("/home/olli/claude/transfer/linux_kit/starsiege/recon/program/code/persistent.cpp", "w").write("\n".join(src) + "\n")
