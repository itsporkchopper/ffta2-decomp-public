#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeFindUnitActorAtTileArgumentFormat[];
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_FindUnitAtTile(u8 *, u32, u32);
s32 BattleScriptNative_FindUnitActorAtTile(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeFindUnitActorAtTileArgumentFormat, &a, &b);
    *(s32 *)(vmView + 0x208) = UnitActor_FindUnitAtTile(Battle_GetContext() + 0x1b8 + 0x9c00, a & 0xff, b & 0xff);
    return 2;
}
