// Reconstruction (index of the esBeamRenderImage parts; the 1999 file is NOT reconstructed whole: only the parts below compile and match).
// File bounds (GUESS 0.5): retail 0x4909f8 (ESBeamRenderImage::render, the first vtable user) to 0x494248 (end of the TaggedClass<ESBeam> block);
// 0x49045c-0x4908ac are helpers called from Tank/Flyer/Projectile and SimCameraWaypoint code (other files), 0x494250.. is the next file's type
// descriptor tail. Layout and evidence: include/esBeamRenderImage_p.h.
//   esBeamRenderImage_p1.cpp  0x491504-0x4916c0  ESBeam resetState, pickMode            (exact)
//   esBeamRenderImage_p2.cpp  0x4929c4-0x492cf8  ESBeam stepA, stepB, setupNode         (exact)
//   esBeamRenderImage_p3.cpp  0x493170-0x4933c8  ESBeam event/add/remove/query handlers (see report)
// Not written: render 0x4909f8 (2460 B), constructors/dtor 0x4913a8-0x4914ac, 0x4916c0, 0x491d64, 0x492364, 0x492cf8, 0x492f58, 0x4933c8,
// pack/unpackUpdate 0x493aa0/0x493d28 and the tail 0x493fe8-0x494248.
