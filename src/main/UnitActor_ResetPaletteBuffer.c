#include "types.h"
extern void Palette_Desaturate(u32 a, u32 b, u32 c, u32 d);
extern void MI_CpuCopy8(u32 a, u32 b, u32 c);
typedef struct {
    u8 pad[0xd8];
    u16 d8;
    u8 pad2[0xe4 - 0xda];
    u32 paletteBuffer;
    u32 sourcePalette;
    u16 paletteSizeBytes;
} O;
void UnitActor_ResetPaletteBuffer(O *actor)
{
    u32 colorCount = (u16)(actor->paletteSizeBytes >> 1);
    if (actor->d8 == 1) {
        Palette_Desaturate(actor->paletteBuffer, actor->sourcePalette, 0x1f, colorCount);
        return;
    }
    MI_CpuCopy8(actor->sourcePalette, actor->paletteBuffer, actor->paletteSizeBytes);
}
