#include "types.h"
extern u8 *Battle_GetContext(void);
extern void UnitActor_SetHideMark(u8 *a, s32 b);
extern void UnitActor_SetVisible(u8 *a, s32 b);
extern void UnitActor_SetAlpha(u8 *a, s32 b);

void UnitActorManager_ShowAllActorsOpaque(void)
{
    u8 *p = *(u8 **)(Battle_GetContext() + 0xc000 + 0x358);
    goto cond;
body:
    UnitActor_SetHideMark(p, 0);
    UnitActor_SetVisible(p, 1);
    UnitActor_SetAlpha(p, 0x1f);
    p = *(u8 **)p;
cond:
    if (p != 0) goto body;
}
