#include "types.h"

typedef struct { u32 actionContext; u8 f4[4]; u32 parentTask; u8 pad[0x210]; u32 *preparedResources; u8 pad2[8]; u32 f228; } ActionScriptTaskStateAccess;
typedef struct { u8 pad[0x14]; u16 scriptId; } ActionScriptResourceAccess;
extern u32 BattleVisual_GetEffectiveAbilityId(u32 a);
extern ActionScriptResourceAccess *SystemData_GetAbilityVisualEntry(u32 a);
extern void BattleScript_RunActionProgram(void *a, u32 b, u32 c, u32 d);
extern void Task_Resume(u32 a);

void BattleVisual_RunActionScriptTask(u32 *task)
{
    ActionScriptTaskStateAccess *visualState = (ActionScriptTaskStateAccess *)task[2];
    ActionScriptResourceAccess *r = SystemData_GetAbilityVisualEntry(BattleVisual_GetEffectiveAbilityId(visualState->actionContext));
    BattleScript_RunActionProgram(visualState->f4, r->scriptId, visualState->preparedResources[2], 0);
    Task_Resume(visualState->parentTask);
    *(u32 *)((u8 *)visualState + 0x224) = 0;
}
