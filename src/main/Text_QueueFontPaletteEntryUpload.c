#include "types.h"
extern struct { u8 pad[0x14]; u8 *paletteEntries; } gTextFontPaletteBlockCount;
extern s32 TransferQueue_Push();
s32 Text_QueueFontPaletteEntryUpload(s32 paletteEntryIndex)
{
    u32 entryByteOffset = paletteEntryIndex << 3;
    return TransferQueue_Push(0x1f, entryByteOffset, gTextFontPaletteBlockCount.paletteEntries + entryByteOffset, 8);
}
