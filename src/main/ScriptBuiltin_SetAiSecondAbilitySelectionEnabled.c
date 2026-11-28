#include "types.h"
typedef struct { s32 f0; u8 f4, f5; u8 pad[4]; u16 fa : 16; } G;
typedef struct { u16 pad0[5]; u16 pad : 2; u16 f4 : 1; } X;
extern const char gScriptBuiltinSetAiSecondAbilitySelectionEnabledArgumentFormat[];
extern G *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_SetAiSecondAbilitySelectionEnabled(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSetAiSecondAbilitySelectionEnabledArgumentFormat, &a);
    if (a != 0) {
        ((X *)gBattleCurrentUnitAiRuntime)->f4 = 1;
    } else {
        ((X *)gBattleCurrentUnitAiRuntime)->f4 = 0;
    }
    return 2;
}
