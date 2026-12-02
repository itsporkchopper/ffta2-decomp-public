#include "types.h"

extern s32 Text_CountExpandedUnits(u8 *text);
extern s32 GraphicsHeap_GetAndAdvanceGlyphUploadCursor(s32 n);
extern u8 *Text_BuildGlyphUpload(s32 destination, s32 text, s32 unused, s32 z);

u8 *Text_AllocAndBuildGlyphUploadFromLinearBuffer(s32 encodedText, s32 *out, s32 glyphBuildArgument)
{
    s32 expandedUnitCount = Text_CountExpandedUnits(encodedText);
    return Text_BuildGlyphUpload(*out = GraphicsHeap_GetAndAdvanceGlyphUploadCursor(expandedUnitCount << 6), encodedText, glyphBuildArgument, 0);
}
