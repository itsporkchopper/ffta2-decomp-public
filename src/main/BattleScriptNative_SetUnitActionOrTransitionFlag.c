#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetUnitActionOrTransitionFlagArgumentFormat[];
extern u8 *Battle_GetContext(void);
typedef struct G { u8 pad[0xc458]; u8 b0 : 1; } G;
s32 BattleScriptNative_SetUnitActionOrTransitionFlag(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetUnitActionOrTransitionFlagArgumentFormat, &a);
    ((G *)Battle_GetContext())->b0 = a;
    return 2;
}
