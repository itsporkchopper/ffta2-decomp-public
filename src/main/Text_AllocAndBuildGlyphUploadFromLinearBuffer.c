#include "types.h"

extern s32 Text_CountExpandedUnits(void);
extern s32 GraphicsHeap_GetAndAdvanceGlyphUploadCursor(s32 a);
extern void Text_BuildGlyphUpload(s32 r, s32 a, s32 c, s32 z);

void Text_AllocAndBuildGlyphUploadFromLinearBuffer(s32 a, s32 *out, s32 c)
{
    s32 n = Text_CountExpandedUnits();
    Text_BuildGlyphUpload(*out = GraphicsHeap_GetAndAdvanceGlyphUploadCursor(n << 6), a, c, 0);
}
