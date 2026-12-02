#include "types.h"
#include "unit_actor.h"

extern void *UnitActor_GetUnit(void *actor);
extern u32 Unit_IsNeukhiaCore(void *unit);
extern u32 Unit_IsNeukhiaWisp(void *a);
extern void Palette_TintByGrayLevel(u32 dst, u32 src, u32 tint, u32 strength, u32 colorCount);
extern void Palette_AddTint(u32 dst, u32 src, u32 tint, u32 strength, u32 colorCount);
extern void Palette_Desaturate(u32 dst, u32 src, u32 strength, u32 n);
extern void UnitActor_BindPaletteOverride(void *actor);

void UnitActor_ApplyPaletteTint(UnitActor *actor, u32 tintColor)
{
    u32 colorCount = (u16)((s32)actor->paletteByteCount >> 1);
    if (colorCount == 0) return;
    if (Unit_IsNeukhiaCore(UnitActor_GetUnit(actor)) != 0 || Unit_IsNeukhiaWisp(UnitActor_GetUnit(actor)) != 0) {
        Palette_TintByGrayLevel(actor->paletteBuffer, actor->sourcePalette, tintColor, 0x1f, colorCount);
    } else if (actor->paletteEffectMode != 1) {
        Palette_AddTint(actor->paletteBuffer, actor->sourcePalette, tintColor, 0x1f, colorCount);
    } else {
        u32 paletteBuffer;
        Palette_Desaturate(actor->paletteBuffer, actor->sourcePalette, 0x1f, colorCount);
        paletteBuffer = actor->paletteBuffer;
        Palette_AddTint(paletteBuffer, paletteBuffer, tintColor, 0x1f, colorCount);
    }
    UnitActor_BindPaletteOverride(actor);
}
