#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern s32 UnitActor_GetAnimationId(void);
extern s32 MenuWidget_GetUnitPreviewAnimationId(s32 a);
extern s32 Unit_IsTypeRange9DToA2(s32 a);
extern s32 UnitActor_GetWorkingEntryAnimationId(s32 a, s32 b);
extern void UnitActor_QueueAnimationByUnit(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void UnitActor_SetAnimationLooping(u8 *a, s32 b);
extern void UnitActor_PruneAnimationCaches(u8 *a, u8 *b, s32 c);

void UnitActor_ConfigureWorkingEntryAnimationByUnit(s32 a, s32 b, s32 c, s32 d)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    s32 cur, want;
    if (h == 0) return;
    cur = UnitActor_GetAnimationId();
    if (c != 0) {
        want = MenuWidget_GetUnitPreviewAnimationId(b);
    } else {
        want = UnitActor_GetWorkingEntryAnimationId(b, Unit_IsTypeRange9DToA2(a));
    }
    if (cur != want) {
        u8 f = (c != 0) ? 4 : 0;
        UnitActor_QueueAnimationByUnit(a, want, 0, f, d);
        return;
    }
    UnitActor_SetAnimationLooping(h, c != 0);
    if (d == 0) return;
    UnitActor_PruneAnimationCaches(Battle_GetContext() + 0x1b8 + 0x9c00, h, cur);
}
