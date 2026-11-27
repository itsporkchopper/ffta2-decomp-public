#include "types.h"
extern const char gScriptBuiltinWriteEntryPlacementTileOutputsArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_CountUnitMatches(s32, s32, s32, s32);
extern void ResourceLoad_GetEntryPlacementTile(s32, u8 *, u8 *);
void ScriptBuiltin_WriteEntryPlacementTileOutputs(void *s)
{
    s32 a;
    s32 *b;
    s32 *c;
    u8 pr[2];
    ScriptVm_ReadArguments(s, gScriptBuiltinWriteEntryPlacementTileOutputsArgumentFormat, &a, &b, &c);
    if (a < 0) {
        a = (u8)Battle_CountUnitMatches(1, 0, 0, 0);
        return;
    }
    ResourceLoad_GetEntryPlacementTile(a, &pr[1], &pr[0]);
    *b = pr[1];
    *c = pr[0];
}
