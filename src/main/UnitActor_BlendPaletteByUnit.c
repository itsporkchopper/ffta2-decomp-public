#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void UnitActor_BlendPalette(u8 *a, s32 b, s32 c, s32 d);

void UnitActor_BlendPaletteByUnit(s32 unit, s32 mode, s32 color, s32 blendWeight)
{
    u8 *actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit);
    if (actor == 0) return;
    UnitActor_BlendPalette(actor, color, blendWeight, mode);
}
