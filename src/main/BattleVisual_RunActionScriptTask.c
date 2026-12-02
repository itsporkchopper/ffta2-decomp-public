#include "ability_data.h"

typedef struct { u32 actionContext; u8 f4[4]; u32 parentTask; u8 pad[0x210]; u32 *preparedResources; u8 pad2[8]; u32 f228; } ActionScriptTaskStateAccess;
extern u32 BattleVisual_GetEffectiveAbilityId(u32 actionContext);
extern void BattleScript_RunActionProgram(void *self, u32 scriptResourceId, u32 scriptVm, u32 flag);
extern void Task_Resume(u32 task);

void BattleVisual_RunActionScriptTask(u32 *task)
{
    ActionScriptTaskStateAccess *visualState = (ActionScriptTaskStateAccess *)task[2];
    AbilityVisualEntry *abilityVisual = SystemData_GetAbilityVisualEntry(BattleVisual_GetEffectiveAbilityId(visualState->actionContext));
    BattleScript_RunActionProgram(visualState->f4, abilityVisual->scriptId, visualState->preparedResources[2], 0);
    Task_Resume(visualState->parentTask);
    *(u32 *)((u8 *)visualState + 0x224) = 0;
}
