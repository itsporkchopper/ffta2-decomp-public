#include "types.h"

extern void *UnitActor_GetUnit(void *o);
extern u32 Unit_IsType89(void *a);
extern u32 Unit_IsType8A(void *a);
extern void Palette_TintByGrayLevel(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void Palette_AddTint(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void Palette_Desaturate(u32 a, u32 b, u32 c, u32 d);
extern void UnitActor_BindPaletteOverride(void *o);

typedef struct {
    u8 pad[0xd8];
    u16 paletteEffectMode;
    u8 pad2[0xe4 - 0xda];
    u32 paletteBuffer;
    u32 sourcePalette;
    u16 paletteByteCount;
} ActorPaletteAccess;

void UnitActor_ApplyPaletteTint(ActorPaletteAccess *actor, u32 tintColor)
{
    u32 colorCount = (u16)((s32)actor->paletteByteCount >> 1);
    if (colorCount == 0) return;
    if (Unit_IsType89(UnitActor_GetUnit(actor)) != 0 || Unit_IsType8A(UnitActor_GetUnit(actor)) != 0) {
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
