#include "battle_action.h"
#include "script_vm.h"

extern UnitAiAbilityList *Battle_GetCurrentAiAbilityList(UnitAiRuntime *aiContext);
extern s16 List_Count(UnitAiAbilityRecord *node);
s32 ScriptBuiltin_CountAiAbilities(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    UnitAiAbilityList *h = Battle_GetCurrentAiAbilityList(gBattleCurrentUnitAiRuntime[0]);
    h->linkedAbilityCount = List_Count(h->head);
    vmView->intResult = h->linkedAbilityCount;
    return 2;
}
