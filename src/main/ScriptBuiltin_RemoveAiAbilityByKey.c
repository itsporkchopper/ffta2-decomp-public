#include "battle_action.h"
#include "script_vm.h"

extern const char gScriptBuiltinRemoveAiAbilityByKeyArgumentFormat[];
extern UnitAiAbilityList *Battle_GetCurrentAiAbilityList(UnitAiRuntime *aiContext);
extern UnitAiAbilityRecord *List_FindByKey(UnitAiAbilityRecord *node, s32 key);
extern void List_RemoveAndUpdateHead(UnitAiAbilityList *, UnitAiAbilityRecord *);
s32 ScriptBuiltin_RemoveAiAbilityByKey(void *vmContext, u32 functionId)
{
    UnitAiRuntime *battleCurrentUnitAiRuntime = gBattleCurrentUnitAiRuntime[0];
    s32 key;
    UnitAiAbilityList *abilityList;
    UnitAiAbilityRecord *foundNode;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinRemoveAiAbilityByKeyArgumentFormat, &key);
    abilityList = Battle_GetCurrentAiAbilityList(battleCurrentUnitAiRuntime);
    foundNode = List_FindByKey(abilityList->head, key);
    if (foundNode != 0) List_RemoveAndUpdateHead(abilityList, foundNode);
    return 2;
}
