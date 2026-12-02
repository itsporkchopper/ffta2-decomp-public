#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern u32 UnitActor_FindUnitAtTile(u8 *, u8, u8);
extern const u8 gScriptBuiltinFindUnitAtTileArgumentFormat[];
s32 ScriptBuiltin_FindUnitAtTile(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    u32 tileX;
    u32 tileY;
    ScriptVm_ReadArguments(self, gScriptBuiltinFindUnitAtTileArgumentFormat, &tileX, &tileY);
    self->intResult = UnitActor_FindUnitAtTile((u8 *)&Battle_GetContext()->actorManager, tileX, tileY);
    return 2;
}
