#include "battle_context.h"
#include "script_vm.h"
extern const char gBattleScriptNativeFindUnitActorAtTileArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_FindUnitAtTile(u8 *, u32, u32);
s32 BattleScriptNative_FindUnitActorAtTile(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 tileX, tileY;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeFindUnitActorAtTileArgumentFormat, &tileX, &tileY);
    vmView->intResult = UnitActor_FindUnitAtTile((u8 *)&Battle_GetContext()->actorManager, tileX & 0xff, tileY & 0xff);
    return 2;
}
