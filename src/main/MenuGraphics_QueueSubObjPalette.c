#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, paletteByteCount; u8 *paletteData; s32 paletteOffset; u32 f1c, f20; } O;
extern void TransferQueue_Push(u32 a, u32 b, u8 *c, u32 d);
void MenuGraphics_QueueSubObjPalette(O *palette)
{
    if (palette->paletteOffset != -1) {
        return;
    }
    palette->paletteOffset = 0;
    TransferQueue_Push(0x1e, 0, palette->paletteData, palette->paletteByteCount);
}
