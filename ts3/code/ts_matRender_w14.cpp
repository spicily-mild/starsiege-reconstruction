//---------------------------------------------------------------------------
//	ts_matRender_w14.cpp   (reconstruction, retail 1.000: second set of TS material render routines)
//---------------------------------------------------------------------------
// Bounds (evidence): retail 0x60d364-0x60e1d4, directly after ts_matRender.cpp (swapped, ends 0x60d364) and before
// 0x60e1d4 (a PointArray function, ts_PointArray.cpp). 11 routines, one per row of Material::resolveRender's table
// (ST FT NR FR NT SR NP FP SP NTU NTA, see ts_material.cpp lines 66-79), stored at Material+8 (fnRenderFace). The ts_material.cpp
// comment says the block ends at 0x60e19c: the last routine (NTAFace, 56 B at 0x60e19c-0x60e1d4) is the eleventh row's, shading
// none. Starts: 60d364 S, 60d634 F, 60d7c4 N, 60d7fc F, 60d98c N, 60d9c4 S, 60dc94 N, 60dccc F, 60de5c S, 60e12c NTU, 60e19c N.
// The float literals of the flat routines sit in _TEXT behind each routine (as in the first set).
// Each "Face" routine only lights/shades the three vertices and draws: the state setup is done by the first-set routine
// (Material::prepareRender, swapped). Names are guesses (0.2) from ts_material.cpp; Tribes merged each pair.
//---------------------------------------------------------------------------

#include <ts_material.h>
#include <ts_pointArray.h>
#include <ts_shapeInst.h>
#include <ts_celAnimMesh.h>
#include <g_surfac.h>
#include <g_bitmap.h>

//--------------------------------------------------------
// macros defined to statics hanging off material
//--------------------------------------------------------
#define first     (TSMaterial::firstVert)
#define fVerts    (TSMaterial::pVerts)
#define scale     (TSMaterial::scale)
#define origin    (TSMaterial::origin)
#define pFace     ((const TS::CelAnimMesh::Face*) face)
#define srf       (TSMaterial::srf)
#define pa        (TSMaterial::pa)
#define shapeInst (TSMaterial::si)

//--------------------------------------------------------
// lighting macros used by various renderers
//--------------------------------------------------------

#define SmoothShade() \
   int idx = pFace->fVIP[0].fVertexIndex;               \
   pa->lightPoint( first + idx, fVerts[idx],            \
                   scale, origin );                     \
   idx = pFace->fVIP[1].fVertexIndex;                   \
   pa->lightPoint( first + idx, fVerts[idx],            \
                   scale, origin );                     \
   idx = pFace->fVIP[2].fVertexIndex;                   \
   pa->lightPoint( first + idx, fVerts[idx],            \
                   scale, origin );                     \
   srf->setShadeSource( GFX_SHADE_VERTEX )


#define FlatShade() \
   int idx = pFace->fVIP[0].fVertexIndex;               \
   pa->lightPoint( first + idx, fVerts[ idx ],          \
                  scale, origin );                  \
   TransformedVertex & tv =                             \
      pa->getTransformedVertex( first + idx );          \
   ColorF &intens = tv.fColor.color;                    \
   float sh = intens.red * 0.299f +                     \
              intens.blue * 0.587f +                    \
              intens.green * 0.114f;                    \
   if (sh > 1.0f)                                       \
      sh = 1.0f;                                        \
   srf->setShadeSource( GFX_SHADE_CONSTANT );           \
   srf->setConstantShade( sh )   /* retail 1.000: shade source first (Tribes sets the shade first) */

#define NoShade() \
   srf->setShadeSource(GFX_SHADE_CONSTANT);             \
   srf->setConstantShade(1.0)

#define NoShadeTextureTranslucent() \
   srf->setShadeSource(GFX_SHADE_NONE)
         
//--------------------------------------------------------


namespace TS
{

void matrenderSTFace(const Material * mat, const char * face)
{
   mat;
   SmoothShade();
   pa->drawTriangle( pFace->fVIP, first);
}

void matrenderFTFace(const Material * mat, const char * face)
{
   mat;
   FlatShade();
   pa->drawTriangle( pFace->fVIP, first);
}

void matrenderNRFace(const Material * mat, const char * face)
{
   mat;
   NoShade();
   pa->drawTriangle( pFace->fVIP, first);
}

void matrenderFRFace(const Material * mat, const char * face)
{
   mat;
   FlatShade();
   pa->drawTriangle( pFace->fVIP, first);
}

void matrenderNTFace(const Material * mat, const char * face)
{
   mat;
   NoShade();
   pa->drawTriangle( pFace->fVIP, first);
}

void matrenderSRFace(const Material * mat, const char * face)
{
   mat;
   SmoothShade();
   pa->drawTriangle( pFace->fVIP, first);
}

void matrenderNPFace(const Material * mat, const char * face)
{
   mat;
   NoShade();
   pa->drawTriangle( pFace->fVIP, first);
}

void matrenderFPFace(const Material * mat, const char * face)
{
   mat;
   FlatShade();
   pa->drawTriangle( pFace->fVIP, first);
}

void matrenderSPFace(const Material * mat, const char * face)
{
   mat;
   SmoothShade();
   pa->drawTriangle( pFace->fVIP, first);
}

void matrenderNTUFace(const Material * mat, const char * face)
{
   mat;
   NoShadeTextureTranslucent();
   if (shapeInst->fTranslucentZTest)
   {
      srf->setZTest(GFX_ZTEST);
      pa->drawTriangle( pFace->fVIP, first);
      srf->setZTest(GFX_ZTEST_AND_WRITE);
   }
   else
      pa->drawTriangle( pFace->fVIP, first);
}

void matrenderNTAFace(const Material * mat, const char * face)
{
   mat;
   NoShade();
   pa->drawTriangle( pFace->fVIP, first);
}

}; // namespace TS
