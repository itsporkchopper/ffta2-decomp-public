#include "types.h"

extern s32 Text_CountExpandedUnits(void);
extern s32 func_020a19f0(s32 a);
extern void Text_BuildGlyphUpload(s32 r, s32 a, s32 c, s32 z);

void Text_AllocAndBuildGlyphUploadFromLinearBuffer(s32 a, s32 *out, s32 c)
{
    s32 n = Text_CountExpandedUnits();
    Text_BuildGlyphUpload(*out = func_020a19f0(n << 6), a, c, 0);
}
