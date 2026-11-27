#include "types.h"
extern struct { u8 pad[0x14]; u8 *f14; } gTextFontPaletteBlockCount;
extern s32 TransferQueue_Push();
s32 Text_QueueFontPaletteEntryUpload(s32 i)
{
    u32 off = i << 3;
    return TransferQueue_Push(0x1f, off, gTextFontPaletteBlockCount.f14 + off, 8);
}
