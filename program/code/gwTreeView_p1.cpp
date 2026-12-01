// Reconstruction (retail 1.000 0x4a9978, 44 B): the out-of-line copy of GWTreeList::~GWTreeList (deleting dtor, vtable 0x6c9028 slot 0).
// Bounds: see the report (recon/notes/reports/gwtreeview_2026-12-01.md). A 1999 file's inline members emitted for the vtable; the
// next 16 B at 0x4a99a4 (GWWindow::update, inline UpdateWindow(hWnd)) cannot be reproduced (inline in gwBase.h).
#include "gwTreeView_p.h"
#include <g_bitmap.h>

GWTreeList::~GWTreeList()
{
}
