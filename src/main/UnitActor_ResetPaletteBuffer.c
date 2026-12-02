#include "types.h"
#include "unit_actor.h"
extern void Palette_Desaturate(u32 dst, u32 src, u32 strength, u32 colorCount);
extern void MI_CpuCopy8(u32 source, u32 destination, u32 byteCount);
void UnitActor_ResetPaletteBuffer(UnitActor *actor)
{
    u32 colorCount = (u16)(actor->paletteByteCount >> 1);
    if (actor->paletteEffectMode == 1) {
        Palette_Desaturate(actor->paletteBuffer, actor->sourcePalette, 0x1f, colorCount);
        return;
    }
    MI_CpuCopy8(actor->sourcePalette, actor->paletteBuffer, actor->paletteByteCount);
}
