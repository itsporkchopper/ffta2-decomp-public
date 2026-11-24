#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10; u8 *paletteData; s32 paletteOffset; u32 f1c, f20; } O;
extern void MI_CpuFill8(u32 a, u32 b, u32 c);
extern void Mem_FreeThunk(u8 *a);
void MenuGraphics_ReleaseSubObjPalette(O *palette, s32 clearPalette)
{
    if (palette->paletteOffset != -1) {
        if (clearPalette != 0) {
            MI_CpuFill8(0x5000600, 0, 0x200);
        }
        palette->paletteOffset = -1;
    }
    if (palette->paletteData != 0) {
        Mem_FreeThunk(palette->paletteData);
        palette->paletteData = 0;
    }
}
