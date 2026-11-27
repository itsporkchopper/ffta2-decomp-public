#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void UnitActor_SetPaletteDesaturationEnabled(u8 *a0, u8 *a1, s32 a2);

void UnitActor_SetPaletteDesaturationEnabledByUnit(s32 a, s32 b)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    UnitActor_SetPaletteDesaturationEnabled(Battle_GetContext() + 0x1b8 + 0x9c00, h, b);
}
