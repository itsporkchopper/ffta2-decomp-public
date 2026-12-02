#include "battle_context.h"
#include "unit_actor.h"
#include "script_vm.h"
extern const char gScriptBuiltinReleaseUnitTileSearchRequestArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern UnitActor *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void Battle_CancelTileSearchRequest(void *request);
extern void Mem_Free(void *ptr);
s32 ScriptBuiltin_ReleaseUnitTileSearchRequest(void *self, u32 functionId)
{
    s32 unit;
    UnitActor *unitActor;
    ScriptVm_ReadArguments(self, gScriptBuiltinReleaseUnitTileSearchRequestArgumentFormat, &unit);
    unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor != 0) {
        if (unitActor->tileSearchRequest == 0) return 2;
        Battle_CancelTileSearchRequest(unitActor->tileSearchRequest);
        Mem_Free(unitActor->tileSearchRequest);
        unitActor->tileSearchRequest = 0;
    }
    return 2;
}
