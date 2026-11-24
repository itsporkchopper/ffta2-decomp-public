#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, paletteByteCount; u8 *paletteData; s32 paletteOffset; u32 f1c, f20; } O;
extern void DC_FlushRange(u8 *a, u32 b);
extern void GXS_LoadOBJPltt(u8 *a, s32 b, u32 c);
extern void Mem_FreeThunk(u8 *a);
void MenuGraphics_UploadSubObjPalette(O *palette)
{
    if (palette->paletteOffset != -1) {
        return;
    }
    palette->paletteOffset = 0;
    DC_FlushRange(palette->paletteData, palette->paletteByteCount);
    GXS_LoadOBJPltt(palette->paletteData, palette->paletteOffset, palette->paletteByteCount);
    if (palette->f20 & 1) {
        return;
    }
    Mem_FreeThunk(palette->paletteData);
    palette->paletteData = 0;
}
