#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char gScriptBuiltinFindDestinationNearTileArgumentFormat[];
extern void *gBattleCurrentUnitAiRuntime;
extern s32 Battle_FindReachableDestinationNearTile(void *, s32, s32, s32, s32);
s32 ScriptBuiltin_FindDestinationNearTile(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b, c, d;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindDestinationNearTileArgumentFormat, &a, &b, &c, &d);
    vmView->f208 = Battle_FindReachableDestinationNearTile(gBattleCurrentUnitAiRuntime, a, b, c, d);
    return 2;
}
