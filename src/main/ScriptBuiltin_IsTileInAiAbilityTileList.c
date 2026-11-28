#include "types.h"
extern u8 gScriptBuiltinIsTileInAiAbilityTileListArgumentFormat[];
extern u8 *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(u8 *o, u8 *fmt, u32 *a, u32 *b, u32 *c, u32 *d, u32 *e);
extern u32 Battle_IsTileInAiAbilityTileList(u8 *g, u32 a, u32 b, u32 c, u32 d, u32 e);
s32 ScriptBuiltin_IsTileInAiAbilityTileList(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    u32 a, b, c, d, e;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinIsTileInAiAbilityTileListArgumentFormat, &a, &b, &c, &d, &e);
    *(u32 *)(vmView + 0x208) = Battle_IsTileInAiAbilityTileList(gBattleCurrentUnitAiRuntime, (u16)a, (u8)b, (u8)c, (u8)d, (u8)e);
    return 2;
}
