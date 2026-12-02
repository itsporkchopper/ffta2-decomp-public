#include "battle_context.h"
#include "script_vm.h"
extern const char gBattleScriptSetUnsortedSpritePositionCallbackFlagArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
s32 BattleScriptNative_SetUnsortedSpritePositionCallbackFlag(void *vmContext, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vmContext, gBattleScriptSetUnsortedSpritePositionCallbackFlagArgumentFormat, &a);
    if (a != 0) {
        Battle_GetContext()->spriteAnimManager.managerFlags &= ~2;
    } else {
        Battle_GetContext()->spriteAnimManager.managerFlags |= 2;
    }
    return 2;
}
