#include "types.h"

extern s32 Text_CountExpandedUnits(void);
extern s32 Heap_AllocById(s32 a, s32 b);
extern void Text_BuildGlyphUpload(s32 r, s32 a, s32 c, s32 z);

void Text_AllocAndBuildGlyphUpload(s32 a, s32 *out, s32 c, s32 d)
{
    s32 n = Text_CountExpandedUnits();
    Text_BuildGlyphUpload(*out = Heap_AllocById(d, n << 6), a, c, 0);
}
