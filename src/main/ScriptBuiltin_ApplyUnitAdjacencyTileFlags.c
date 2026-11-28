#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinApplyUnitAdjacencyTileFlagsArgumentFormatStorage[];
extern void Battle_ApplyUnitAdjacencyTileFlags(s32);
s32 ScriptBuiltin_ApplyUnitAdjacencyTileFlags(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinApplyUnitAdjacencyTileFlagsArgumentFormatStorage, &a);
    Battle_ApplyUnitAdjacencyTileFlags(a);
    return 2;
}
