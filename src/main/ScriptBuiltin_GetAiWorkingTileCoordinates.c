#include "types.h"
#include "script_vm.h"
#include "battle_action.h"
extern const char gScriptBuiltinGetAiWorkingTileCoordinatesArgumentFormat[];
s32 ScriptBuiltin_GetAiWorkingTileCoordinates(void *vm, u32 functionId)
{
    s32 *a, *b;
    ScriptVm_ReadArguments(vm, gScriptBuiltinGetAiWorkingTileCoordinatesArgumentFormat, &a, &b);
    *a = gBattleCurrentUnitAiRuntime[0]->sourceTileX;
    *b = gBattleCurrentUnitAiRuntime[0]->sourceTileY;
    return 2;
}
