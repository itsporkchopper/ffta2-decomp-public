#include "types.h"
typedef struct { s32 f0; u8 f4, f5; } G;
extern const char gScriptBuiltinSetAiWorkingUnitArgumentFormat[];
extern G *data_02131168;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 Unit_GetBattleSlotProperty(s32, s32);
s32 ScriptBuiltin_SetAiWorkingUnit(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, gScriptBuiltinSetAiWorkingUnitArgumentFormat, &a);
    data_02131168->f0 = a;
    data_02131168->f4 = Unit_GetBattleSlotProperty(a, 0x2e);
    data_02131168->f5 = Unit_GetBattleSlotProperty(a, 0x2f);
    return 2;
}
