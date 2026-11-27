#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void UnitActor_QueuePaletteTint(u8 *a, u8 *b, s32 c, s32 d, s32 e);

void UnitActor_QueuePaletteTintByUnit(s32 a, s32 b, s32 c, s32 d)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    UnitActor_QueuePaletteTint(Battle_GetContext() + 0x1b8 + 0x9c00, h, b, c, d);
}
