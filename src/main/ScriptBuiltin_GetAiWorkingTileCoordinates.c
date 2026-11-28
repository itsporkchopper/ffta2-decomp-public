#include "types.h"
typedef struct { s32 f0; u8 f4, f5; } G;
extern const char gScriptBuiltinGetAiWorkingTileCoordinatesArgumentFormat[];
extern G *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_GetAiWorkingTileCoordinates(void *vm, u32 functionId)
{
    s32 *a, *b;
    ScriptVm_ReadArguments(vm, gScriptBuiltinGetAiWorkingTileCoordinatesArgumentFormat, &a, &b);
    *a = gBattleCurrentUnitAiRuntime->f4;
    *b = gBattleCurrentUnitAiRuntime->f5;
    return 2;
}
