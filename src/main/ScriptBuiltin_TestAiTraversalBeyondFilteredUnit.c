#include "types.h"
#include "script_vm.h"
#include "battle_action.h"
extern s32 UnitList_CollectUnits(s32, s32, s32 *, s32);
extern s32 Unit_IsEligibleForCommandLoopSelection(s32);
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Unit_IsTileOutsidePositiveYDirection(u32, s32, s32);
extern s32 Battle_FindTraversableTileBeyondUnit(u32, s32, u8 *, u8 *);
s32 ScriptBuiltin_TestAiTraversalBeyondFilteredUnit(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    UnitAiRuntime *battleCurrentUnitAiRuntime = gBattleCurrentUnitAiRuntime[0];
    s32 buf[12];
    u8 b5, b4;
    s32 n, i, a, b;
    n = UnitList_CollectUnits(5, 0, buf, 0xc);
    vmView->intResult = 0;
    i = 0;
    goto cond;
    body:
    {
        if (Unit_IsEligibleForCommandLoopSelection(buf[i]) == 0) goto next;
        a = Unit_GetBattleSlotProperty(buf[i], 0x2e);
        b = Unit_GetBattleSlotProperty(buf[i], 0x2f);
        if (Unit_IsTileOutsidePositiveYDirection(battleCurrentUnitAiRuntime->actingUnit, (u8)a, (u8)b) == 0) goto next;
        if (Battle_FindTraversableTileBeyondUnit(battleCurrentUnitAiRuntime->actingUnit, buf[i], &b5, &b4) == 0) goto next;
        vmView->intResult = 1;
        goto done;
    }
    next:
    i++;
    cond:
    if (i < n) goto body;
    done:
    return 2;
}
