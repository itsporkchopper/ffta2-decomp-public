#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 EventScript_GetSceneMode(void);
static inline BOOL chk(void) { return EventScript_GetSceneMode() == 0x10; }
extern void UnitActor_GetRenderPositionByUnit(s32 a, s16 *b);
extern s32 Unit_GetProperty(s32 a, s32 b);
extern void BattleVisual_EnqueueUnitIndicator(u8 *a, s16 *b, u16 c, u8 d, u8 e, u8 f);

void BattleVisual_QueueUnitValueIndicator(s32 a, s32 b, s32 c, s32 d)
{
    s16 v[4];
    u8 *g;
    s32 fc, fd;
    if (chk()) return;
    UnitActor_GetRenderPositionByUnit(a, v);
    v[1] -= 0x20;
    fc = (c != 0) ? 1 : 0;
    fd = (d != 0) ? 1 : 0;
    g = Battle_GetContext();
    BattleVisual_EnqueueUnitIndicator(*(u8 **)(g + 0xc000 + 0x924), v, b, fd, fc, Unit_GetProperty(a, 2));
}
