#include "types.h"
typedef struct { s32 f0; u8 f4, f5; } G;
extern const char gScriptBuiltinSetAiWorkingUnitArgumentFormat[];
extern G *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 Unit_GetBattleSlotProperty(s32, s32);
s32 ScriptBuiltin_SetAiWorkingUnit(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSetAiWorkingUnitArgumentFormat, &a);
    gBattleCurrentUnitAiRuntime->f0 = a;
    gBattleCurrentUnitAiRuntime->f4 = Unit_GetBattleSlotProperty(a, 0x2e);
    gBattleCurrentUnitAiRuntime->f5 = Unit_GetBattleSlotProperty(a, 0x2f);
    return 2;
}
