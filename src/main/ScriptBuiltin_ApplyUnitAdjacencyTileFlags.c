#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinApplyUnitAdjacencyTileFlagsArgumentFormatStorage[];
extern void Battle_ApplyUnitAdjacencyTileFlags(s32);
s32 ScriptBuiltin_ApplyUnitAdjacencyTileFlags(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, gScriptBuiltinApplyUnitAdjacencyTileFlagsArgumentFormatStorage, &a);
    Battle_ApplyUnitAdjacencyTileFlags(a);
    return 2;
}
