#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinBuildAiAbilityOriginTileListArgumentFormat[];
extern S *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_BuildAiAbilityOriginTileList(void *, s32, s32, s32, s32);
s32 ScriptBuiltin_BuildAiAbilityOriginTileList(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b, c, d;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinBuildAiAbilityOriginTileListArgumentFormat, &a, &b, &c, &d);
    vmView->f208 = Battle_BuildAiAbilityOriginTileList(gBattleCurrentUnitAiRuntime, (u16)a, (u8)b, (u8)c, d);
    return 2;
}
