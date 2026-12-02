#include "battle_context.h"
#include "unit_actor.h"
#include "script_vm.h"
extern const char gScriptBuiltinIsUnitTileSearchDestinationAllowedArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern UnitActor *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern s32 ScriptBuiltin_EnsureUnitTileSearchRequest(void *, u32);
extern s32 Battle_IsTileSearchDestinationAllowed(void *tileSearchRequest, s32 x, s32 y, s32 searchNodeValueLimit);
s32 ScriptBuiltin_IsUnitTileSearchDestinationAllowed(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    s32 unit, tileX, tileY;
    UnitActor *unitActor;
    ScriptVm_ReadArguments(self, gScriptBuiltinIsUnitTileSearchDestinationAllowedArgumentFormat, &unit, &tileX, &tileY);
    unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor != 0) {
        if (unitActor->tileSearchRequest == 0) ScriptBuiltin_EnsureUnitTileSearchRequest(self, 0x108);
        self->intResult = Battle_IsTileSearchDestinationAllowed(unitActor->tileSearchRequest, (u8)tileX, (u8)tileY, 0xff);
    }
    return 2;
}
