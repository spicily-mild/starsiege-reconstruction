// Reconstruction (UNSWAPPED draft p14 of esBeamRenderImage.cpp, retail 1.000 0x494040-0x494250: static initialiser and destructor, ESBeamRenderImage
// destructor/constructor, the template functions of TaggedClass<ESBeam>). Pass 4 (beam4, 2026-11-28). Names GUESSES.
// What the static initialiser 0x494040 builds, in order (retail data 0x6c7568-0x6c7588 and the BSS object 0x720098): three zero words, four words of 1.0,
// one zero word, a RandomGen with seed 0x8377, then the TaggedClass<ESBeam> t (tag 0x107, tag2 0). The types of the first three are GUESSES (0.2):
// Point3F, Point4F (as in the simGuiTSCtrl code) and an int holder; they only have to make the same stores.
#define ESBEAM_CTOR_PART
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

struct BeamZeroInt { int v; BeamZeroInt() : v(0) {} };    // stand-in (GUESS 0.1) for the word at 0x6c7584 that the initialiser clears

Point3F beamZero(0, 0, 0);               // 0x6c7568 GUESS 0.2
Point4F beamOne(1.0f, 1.0f, 1.0f, 1.0f); // 0x6c7574 GUESS 0.2
BeamZeroInt beamWord;                    // 0x6c7584 GUESS 0.1
RandomGen beamRandom(0x8377);            // 0x720098 (BSS; the file's static initialiser builds it with seed 0x8377)
Persistent::TaggedClass<ESBeam> ESBeam::t(0x107);   // 0x6c7588


// Evidence (beam4): the static initialiser 0x494040 and the exit function 0x4940e0 come out exactly as retail (read against retail, same stores, same calls: Point3F
// zero, Point4F 1.0 x4, the int word, RandomGen(0x8377), TaggedClass<ESBeam>(0x107): AbstractTaggedClass ctor, vptr 0x6c764c, tag/tag2, linkTag, typeinfo name,
// convertClassName). The class ESBeamRenderImage has NO declared destructor (an explicit one stores its vptr; retail 0x4940f0 does not: C84) and its
// constructor 0x49411c (RenderItem vptr, SimRenderImage vptr, itype 0x100, sort -1.0, own vptr, Material ctor at +0x74) is also implicit in the 1999 file: both are
// emitted at the END of the file, after the static initialiser/exit, by their users (ESBeam::sub_4916c0 `new ESBeamRenderImage[n]`, ESBeam::~ESBeam
// `delete [] nodes`), which are outside this part. Compiled alone the implicit pair is not emitted, an explicit pair is emitted first: so the tail cannot be a
// swappable part until 0x4916c0 is exact (a probe with two scratch users showed the retail order init, exit, then the communal ctor/dtor).
// Template functions create 0x49420c / dump 0x49422c / initFields 0x494248 of TaggedClass<ESBeam> are communals made with the vtable 0x6c764c by the t constructor.
