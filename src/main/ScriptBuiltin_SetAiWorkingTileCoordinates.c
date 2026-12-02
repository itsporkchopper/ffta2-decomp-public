#include "types.h"
#include "script_vm.h"
#include "battle_action.h"
extern const char gScriptBuiltinSetAiWorkingTileCoordinatesArgumentFormat[];
s32 ScriptBuiltin_SetAiWorkingTileCoordinates(void *vm, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSetAiWorkingTileCoordinatesArgumentFormat, &a, &b);
    gBattleCurrentUnitAiRuntime[0]->sourceTileX = a;
    gBattleCurrentUnitAiRuntime[0]->sourceTileY = b;
    return 2;
}
