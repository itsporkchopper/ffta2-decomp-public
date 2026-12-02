#include "types.h"

extern s32 Text_CountExpandedUnits(u8 *text);
extern s32 Heap_AllocById(s32 heapIndex, s32 sizeBytes);
extern u8 *Text_BuildGlyphUpload(s32 destination, s32 text, s32 unused, s32 z);

u8 *Text_AllocAndBuildGlyphUpload(s32 encodedText, s32 *out, s32 glyphBuildArgument, s32 heapIndex)
{
    s32 expandedUnitCount = Text_CountExpandedUnits(encodedText);
    return Text_BuildGlyphUpload(*out = Heap_AllocById(heapIndex, expandedUnitCount << 6), encodedText, glyphBuildArgument, 0);
}
