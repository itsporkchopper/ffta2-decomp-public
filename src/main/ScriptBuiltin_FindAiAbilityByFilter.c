#include "battle_action.h"
#include "script_vm.h"
extern const char gScriptBuiltinFindAiAbilityByFilterArgumentFormat[];
extern UnitAiAbilityList *Battle_GetCurrentAiAbilityList(UnitAiRuntime *aiContext);
extern s32 Ability_HasPrimeFlintlockOperation(s32);
extern s32 Ability_HasEffectOperation0F(s32);
extern s32 Ability_HasDefendNoDamageOrCounterOperation(s32);
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
s32 ScriptBuiltin_FindAiAbilityByFilter(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 mode;
    s32 i;
    UnitAiAbilityList *abilityList;
    i = (s32)gBattleCurrentUnitAiRuntime[0];
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindAiAbilityByFilterArgumentFormat, &mode);
    abilityList = Battle_GetCurrentAiAbilityList((UnitAiRuntime *)i);
    switch (mode) {
    case 0:
        i = 0;
        vmView->intResult = 0;
        goto c0;
    t0:
        if (Ability_HasPrimeFlintlockOperation(abilityList->records[i].abilityId) != 0) {
            vmView->intResult = abilityList->records[i].abilityId;
            goto end;
        }
        i++;
    c0:
        if (i < abilityList->abilityRecordCount) goto t0;
        abilityList = 0;
        goto end;
    case 1: {
        UnitAiAbilityRecord *abilityEntries;
        i = 0;
        vmView->intResult = 0;
        abilityEntries = abilityList->records;
        goto c1;
    t1:
        if (abilityEntries[i].abilityId == 0x25a) {
            vmView->intResult = abilityEntries[i].abilityId;
            goto end;
        }
        i++;
    c1:
        if (i < ((volatile UnitAiAbilityList *)abilityList)->abilityRecordCount) goto t1;
        abilityEntries = 0;
        goto end;
    }
    case 2:
        i = 0;
        vmView->intResult = 0;
        goto c2;
    t2:
        if (Ability_HasEffectOperation0F(abilityList->records[i].abilityId) != 0) {
            vmView->intResult = abilityList->records[i].abilityId;
            goto end;
        }
        i++;
    c2:
        if (i < abilityList->abilityRecordCount) goto t2;
        abilityList = 0;
        goto end;
    case 3:
        i = 0;
        vmView->intResult = 0;
        goto c3;
    t3:
        if (Ability_HasDefendNoDamageOrCounterOperation(abilityList->records[i].abilityId) != 0) {
            vmView->intResult = abilityList->records[i].abilityId;
            goto end;
        }
        i++;
    c3:
        if (i < abilityList->abilityRecordCount) goto t3;
        goto end;
    }
end:
    return 2;
}
