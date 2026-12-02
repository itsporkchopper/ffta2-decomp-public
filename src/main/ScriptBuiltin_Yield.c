#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinYieldArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
s32 ScriptBuiltin_Yield(void *self, u32 functionId)
{
    s32 frames;
    ScriptVm_ReadArguments(self, gScriptBuiltinYieldArgumentFormat, &frames);
    Battle_GetContext()->task->yield(frames);
    return 2;
}
