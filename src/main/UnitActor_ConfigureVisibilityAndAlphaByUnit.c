#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void UnitActor_SetHideMark(u8 *a, s32 b);
extern void UnitActor_SetVisible(u8 *a, s32 b);
extern void UnitActor_SetAlpha(u8 *a, s32 b);

void UnitActor_ConfigureVisibilityAndAlphaByUnit(s32 a, s32 b)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    UnitActor_SetHideMark(h, b);
    UnitActor_SetVisible(h, b == 0);
    UnitActor_SetAlpha(h, 0x1f);
}
