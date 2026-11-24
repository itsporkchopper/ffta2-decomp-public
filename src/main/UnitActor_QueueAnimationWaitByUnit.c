#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void UnitActor_QueueAnimationWait(u8 *a, u8 *b, s32 c);

void UnitActor_QueueAnimationWaitByUnit(s32 a)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    UnitActor_QueueAnimationWait(Battle_GetContext() + 0x1b8 + 0x9c00, h, 0);
}
