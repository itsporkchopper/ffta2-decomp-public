#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinFindUnitDestinationTowardTileArgumentFormat[];
extern S *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_FindUnitReachableDestinationTowardTile(void *, s32, s32, u8 *, u8 *);
s32 ScriptBuiltin_FindUnitDestinationTowardTile(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    s32 *c, *d;
    u8 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindUnitDestinationTowardTileArgumentFormat, &a, &b, &c, &d);
    vmView->f208 = Battle_FindUnitReachableDestinationTowardTile(gBattleCurrentUnitAiRuntime, (u8)a, (u8)b, &x, &y);
    *c = x;
    *d = y;
    return 2;
}
