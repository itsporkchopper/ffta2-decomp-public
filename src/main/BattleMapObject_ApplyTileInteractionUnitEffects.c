#include "types.h"
typedef struct { u32 f0, f4, f8, fc; u16 f10; u8 pad[0x6]; u8 f18[0xc]; u8 f24[4]; } S;
extern u32 Battle_GetUnitBySlotIndex(u32);
extern s32 BattleVisual_ApplyUnitStateChangeEffectsByUnit(u32, u32, void *, void *, u32, u32, u32, u32, u32, u32);
extern u32 Unit_GetDirection(u32);
extern void UnitActor_QueueAnimationByUnit(u32, u32, u32, u32, u32);
extern void UnitActor_QueueAnimationWaitByUnit(u32);
extern void BattleVisual_QueueUnitValueIndicator(u32, u32, u32, u32);
s32 BattleMapObject_ApplyTileInteractionUnitEffects(S *s, u32 x)
{
    u32 h = Battle_GetUnitBySlotIndex(x);
    if (BattleVisual_ApplyUnitStateChangeEffectsByUnit(h, h, s->f18, s->f24, 0, s->fc, 0, s->f10, 1, 0) == 0) {
        u32 r = Unit_GetDirection(h);
        UnitActor_QueueAnimationByUnit(h, s->f10, r, 0, 0);
    }
    UnitActor_QueueAnimationWaitByUnit(h);
    if (s->fc & 0xc) BattleVisual_QueueUnitValueIndicator(h, s->f8, 0, 0);
    return -1;
}
