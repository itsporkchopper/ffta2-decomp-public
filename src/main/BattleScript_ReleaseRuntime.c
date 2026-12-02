#include "battle_context.h"
#include "script_vm.h"
typedef struct { void *vm; u32 f4; void *loadTask; } BattleScriptRuntimeView;
extern BattleContext *Battle_GetContext(void);
extern void Task_Kill(void *);
extern void Mem_Free(void *);
void BattleScript_ReleaseRuntime(BattleScriptRuntimeView *scriptRuntime)
{
    BattleContext *battleContext;
    void *t;
    s32 activityCount;
    if (scriptRuntime->loadTask != 0) Task_Kill(scriptRuntime->loadTask);
    if (scriptRuntime->vm != 0) {
        t = ScriptVm_Destroy(scriptRuntime->vm);
        if (t != 0) Mem_Free(t);
    }
    battleContext = Battle_GetContext();
    activityCount = battleContext->runtimeActivityCount;
    battleContext->runtimeActivityCount = activityCount - 1;
}
