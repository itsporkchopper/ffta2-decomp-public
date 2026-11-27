#include "types.h"
typedef struct { s32 f0; s32 f4; } L;
extern void *Battle_GetContext(void);
extern s32 BattleVisual_ApplyUnitStateChangeEffects(void *, s32, s32, s32, s32, s32, s32, s32, u16, s32, s32, L *);
extern void UnitActor_QueuePaletteOverrideUpdateByUnit(s32);
extern void UnitActor_QueueSoundEffectByUnit(s32, s32, s32);
s32 BattleVisual_ApplyUnitStateChangeEffectsByUnit(s32 a, s32 b, s32 c, s32 d, s32 p4, s32 p5, s32 p6, u16 p7, s32 p8, s32 p9)
{
    L l;
    s32 r = BattleVisual_ApplyUnitStateChangeEffects(Battle_GetContext(), a, b, c, d, p4, p5, p6, p7, p8, p9, &l);
    if (l.f4 != 0) UnitActor_QueuePaletteOverrideUpdateByUnit(a);
    if (l.f0 != 0) UnitActor_QueueSoundEffectByUnit(a, 0x4f, 0x18);
    return r;
}
