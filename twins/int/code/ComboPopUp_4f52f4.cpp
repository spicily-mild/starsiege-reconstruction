// Reconstruction (partial file, twin integration). Retail 1.000 0x4f52f4-0x4f5314 (1 function, 33 B, no _DATA).
// Code from recon/twins/left2.cpp (twin left2: ComboPopUp::onRender, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the pop-up's render, which renders its child controls.
// The callee is real: SimGui::Control::renderChildControls(GFXSurface*,Point2I,const Box2I&) (swapped simGuiCtrl.cpp,
// 0x5bab2c), declared minimally with its real signature. The base is at offset 0. No virtual specifiers (no vtable here).
class GFXSurface;
struct Point2I { int x; int y; Point2I() {} Point2I(const Point2I& p) { x = p.x; y = p.y; } };
struct Box2I { Point2I a; Point2I b; };
namespace SimGui {
class Control { public: void renderChildControls(GFXSurface* sfc, Point2I offset, const Box2I& updateRect); };
}
class ComboPopUp : public SimGui::Control {
public:
   void onRender(GFXSurface* sfc, Point2I offset, const Box2I& updateRect);
};

// 0x4f52f4
void ComboPopUp::onRender(GFXSurface* sfc, Point2I offset, const Box2I& updateRect)
{
   renderChildControls(sfc, offset, updateRect);
}
