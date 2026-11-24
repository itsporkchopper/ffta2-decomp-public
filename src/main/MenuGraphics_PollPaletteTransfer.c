#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, paletteByteCount; u8 *paletteData; s32 paletteOffset; u32 f1c, f20; } O;
extern s32 GraphicsTransferQueue_ContainsTransfer(u8 *a, s32 b);
extern void Mem_FreeThunk(u8 *a);
s32 MenuGraphics_PollPaletteTransfer(O *palette)
{
    if (palette->paletteData == 0) {
        return 1;
    }
    if (GraphicsTransferQueue_ContainsTransfer(palette->paletteData, palette->paletteOffset) == 0) {
        if (!(palette->f20 & 1)) {
            Mem_FreeThunk(palette->paletteData);
            palette->paletteData = 0;
        }
        return 1;
    }
    return 0;
}
