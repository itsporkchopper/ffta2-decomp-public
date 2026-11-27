#include "types.h"

typedef struct { u8 pad[0x20]; u32 pad0 : 20; u32 f : 1; } G;
typedef struct { u8 pad[0x35]; u8 b35; } S;

extern u16 BattleVisual_GetEffectiveAbilityId(S *s);
extern G *AbilityData_GetRecord(u32 a);
extern void *Battle_GetPrimaryActionUnitList(S *s);

s32 BattleVisual_UsesActionAnimationEffects(S *s)
{
    u32 t;
    if (AbilityData_GetRecord(BattleVisual_GetEffectiveAbilityId(s))->f != 0) goto yes;
    if (Battle_GetPrimaryActionUnitList(s) != 0) goto yes;
    t = s->b35;
    if (t != 0xb && t != 0xa && t != 0xd) goto no;
yes:
    return 1;
no:
    return 0;
}
