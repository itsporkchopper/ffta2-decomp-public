#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty();
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_SetAlphaFactorByUnit();
extern void UnitActor_SetAlphaByUnit();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
void EventScript_SetAllUnitOpacityEnabled(s32 a, s32 b)
{
    u8 *p;
    u32 h;
    s32 i;
    p = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    h = BattleSlot_GetProperty(p, 0x4a);
    if (!z6(h)) {
        if (b != 0) {
            UnitActor_SetAlphaFactorByUnit(h, a != 0 ? 0x1f : 0);
            if (a != 0) p[0x1a] &= ~2; else p[0x1a] |= 2;
        } else {
            UnitActor_SetAlphaByUnit(h, a != 0 ? 0x1f : 0);
            if (a != 0) p[0x1a] &= ~1; else p[0x1a] |= 1;
        }
    }
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
