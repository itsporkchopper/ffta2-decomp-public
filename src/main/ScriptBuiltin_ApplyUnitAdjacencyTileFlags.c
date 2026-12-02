#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinApplyUnitAdjacencyTileFlagsArgumentFormatStorage[];
extern void Battle_ApplyUnitAdjacencyTileFlags(s32);
s32 ScriptBuiltin_ApplyUnitAdjacencyTileFlags(void *vmContext, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinApplyUnitAdjacencyTileFlagsArgumentFormatStorage, &a);
    Battle_ApplyUnitAdjacencyTileFlags(a);
    return 2;
}
