#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_GetAnimationIdOrNone(u8 *a);
extern void UnitActor_PruneAnimationCaches(u8 *a, u8 *b, s32 c);

void BattleVisual_PruneActorAnimationCaches(void)
{
    u8 *p = *(u8 **)(Battle_GetContext() + 0xc000 + 0x358);
    goto cond;
body:
    {
        s32 v = UnitActor_GetAnimationIdOrNone(p);
        UnitActor_PruneAnimationCaches(Battle_GetContext() + 0x1b8 + 0x9c00, p, v);
        p = *(u8 **)p;
    }
cond:
    if (p != 0) goto body;
}
