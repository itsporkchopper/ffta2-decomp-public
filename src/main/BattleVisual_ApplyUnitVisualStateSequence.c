#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
typedef struct { u8 pad[0xa]; u16 f0a; u8 pad2[0x2c]; } E;
typedef struct { u8 pad[0x1a]; u8 cnt : 4; u8 hi : 4; u8 f1b : 4; u8 hi2 : 4; u8 pad2[0x44]; E e[1]; } S;
extern void MI_CpuFill8(void *, s32, s32);
extern void *Battle_GetUnitBySlotIndex(void *);
extern s32 Battle_GetContext(void);
extern void BattleVisual_ApplyUnitVisualStateRecord(s32, void *, s32, E *, s32, void *, s32, s32);
extern void BattleVisual_QueueUnitValueIndicators(void *, E *, s32);
extern void UnitActor_QueueAnimationByUnit(void *, s32, s32, s32, s32);
static inline BOOL lt(E *e) { return e->f0a < 0xff; }
s32 BattleVisual_ApplyUnitVisualStateSequence(S *s, void *x)
{
    u8 buf[8];
    E *e;
    void *h;
    s32 i;
    MI_CpuFill8(buf, 0, 8);
    h = Battle_GetUnitBySlotIndex(x);
    i = 0;
    goto cond;
body:
    e = &s->e[i];
    BattleVisual_ApplyUnitVisualStateRecord(Battle_GetContext(), h, 0, e, 0, buf, 0, 0xff);
    BattleVisual_QueueUnitValueIndicators(h, e, 0);
    i++;
cond:
    if (i < s->cnt) goto body;
    if (lt(e)) {
        UnitActor_QueueAnimationByUnit(h, e->f0a, s->f1b, 0, 0);
    }
    return -1;
}
