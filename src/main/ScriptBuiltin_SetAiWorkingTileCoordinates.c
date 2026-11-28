#include "types.h"
typedef struct { s32 f0; u8 f4, f5; } G;
extern const char gScriptBuiltinSetAiWorkingTileCoordinatesArgumentFormat[];
extern G *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_SetAiWorkingTileCoordinates(void *vm, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSetAiWorkingTileCoordinatesArgumentFormat, &a, &b);
    gBattleCurrentUnitAiRuntime->f4 = a;
    gBattleCurrentUnitAiRuntime->f5 = b;
    return 2;
}
