#include "types.h"
extern struct { u8 pad[0x20]; u8 *resourceBuffer; u32 usedBytes; } gTextFontPaletteBlockCount;
void *Text_AllocateFontResourceBytes(u32 byteCount)
{
    u8 *bufferBase;
    u32 allocOffset;
    byteCount = (byteCount + 3) & ~3;
    bufferBase = gTextFontPaletteBlockCount.resourceBuffer;
    if (bufferBase == 0 || (allocOffset = gTextFontPaletteBlockCount.usedBytes, allocOffset + byteCount > 0x2400)) {
        return 0;
    }
    gTextFontPaletteBlockCount.usedBytes = allocOffset + byteCount;
    return bufferBase + allocOffset;
}
