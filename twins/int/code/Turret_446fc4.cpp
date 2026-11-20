// Reconstruction (partial file, twin integration). Retail 1.000 0x446fc4-0x446ff4 (1 function, 49 B, no _DATA).
// Code from recon/twins/job10.cpp (twin job10, J10E446fc4::selectionContains, verified SAME-SHAPE by scripts/twin_verify.py; 0x446fc4 twin).
// Class, member and file names are GUESSES (confidence 0.3): the class is Turret in the class list (the twin's name is kept).
// No callees. Offsets: the element vector sel at +0x1014 (count), its elements at +0x1020.

struct J10Vec { int count; int alloc; int a2; void **elems; void **begin() { return elems; } void **end() { return elems + count; } };
struct J10E446fc4 { char _p1[0x1014]; J10Vec sel; bool selectionContains(void *ctrl); };

// 0x446fc4
bool J10E446fc4::selectionContains(void *ctrl) {
   void **i;
   for (i = sel.begin(); i != sel.end(); i++)
      if (ctrl == *i) return true;
   return false;
}
