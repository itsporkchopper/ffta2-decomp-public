#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinClassifyAiTileReachabilityArgumentFormat[];
extern S *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_ClassifyUnitAiTileReachability(void *, s32, s32);
s32 ScriptBuiltin_ClassifyAiTileReachability(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinClassifyAiTileReachabilityArgumentFormat, &a, &b);
    vmView->f208 = Battle_ClassifyUnitAiTileReachability(gBattleCurrentUnitAiRuntime, (u8)a, (u8)b);
    return 2;
}
