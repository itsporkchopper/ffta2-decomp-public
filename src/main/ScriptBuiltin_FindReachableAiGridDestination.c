#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinFindReachableAiGridDestinationArgumentFormat[];
extern S *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_FindReachableSortedGridDestination(void *, s32, s32, u8 *);
s32 ScriptBuiltin_FindReachableAiGridDestination(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    s32 *c;
    s32 *d;
    s32 b;
    u8 x[2];
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindReachableAiGridDestinationArgumentFormat, &a, &b, &c, &d);
    vmView->f208 = Battle_FindReachableSortedGridDestination(gBattleCurrentUnitAiRuntime, a, b, x);
    *c = x[0];
    *d = x[1];
    return 2;
}
