#include "types.h"

extern s32 BattleSlot_GetArray(void);
extern s32 BattleSlot_GetProperty(s32 a, s32 b);
extern s32 Unit_GetProperty(s32 a, s32 b);
extern s32 Unit_TestFlagSafe(s32 a, s32 b);
extern s32 BitArray_Test(s32 a, s32 b);
extern void BitArray_Set(s32 a, s32 b, s32 c);
extern void UnitActorManager_ShowAllActorsOpaque(void);

static inline s32 z(s32 a) { return Unit_GetProperty(a, 6) == 0; }

void EventScript_ResetActorVisibility(void)
{
    s32 p;
    s32 r;
    s32 i;
    

    p = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    r = BattleSlot_GetProperty(p, 0x4a);
    if (z(r) != 0) goto next;
    if (Unit_TestFlagSafe(r, 1) != 0) goto next;
    r = Unit_GetProperty(r, 0x27);
    if (r != 0) {
        if (BitArray_Test(r, 0xe) != 0) {
            BitArray_Set(r, 0xe, 0);
        }
    }
next:
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
    UnitActorManager_ShowAllActorsOpaque();
}
