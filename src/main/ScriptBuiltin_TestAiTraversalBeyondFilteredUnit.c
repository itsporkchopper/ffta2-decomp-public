#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void **gBattleCurrentUnitAiRuntime;
extern s32 UnitList_CollectUnits(s32, s32, s32 *, s32);
extern s32 Unit_IsEligibleForCommandLoopSelection(s32);
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Unit_IsTileOutsidePositiveYDirection(void *, s32, s32);
extern s32 Battle_FindTraversableTileBeyondUnit(void *, s32, u8 *, u8 *);
s32 ScriptBuiltin_TestAiTraversalBeyondFilteredUnit(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    void **g = gBattleCurrentUnitAiRuntime;
    s32 buf[12];
    u8 b5, b4;
    s32 n, i, a, b;
    n = UnitList_CollectUnits(5, 0, buf, 0xc);
    vmView->f208 = 0;
    i = 0;
    goto cond;
    body:
    {
        if (Unit_IsEligibleForCommandLoopSelection(buf[i]) == 0) goto next;
        a = Unit_GetBattleSlotProperty(buf[i], 0x2e);
        b = Unit_GetBattleSlotProperty(buf[i], 0x2f);
        if (Unit_IsTileOutsidePositiveYDirection(*g, (u8)a, (u8)b) == 0) goto next;
        if (Battle_FindTraversableTileBeyondUnit(*g, buf[i], &b5, &b4) == 0) goto next;
        vmView->f208 = 1;
        goto done;
    }
    next:
    i++;
    cond:
    if (i < n) goto body;
    done:
    return 2;
}
