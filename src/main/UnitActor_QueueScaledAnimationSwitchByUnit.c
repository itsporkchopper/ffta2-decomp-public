#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void UnitActor_QueueScaledAnimationSwitch(u8 *a0, u8 *a1, s32 a2, s32 a3);

void UnitActor_QueueScaledAnimationSwitchByUnit(s32 unit, s32 b, s32 c)
{
    u8 *actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit);
    if (actor == 0) return;
    UnitActor_QueueScaledAnimationSwitch(Battle_GetContext() + 0x1b8 + 0x9c00, actor, b, c);
}
