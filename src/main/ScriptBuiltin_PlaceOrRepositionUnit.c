#include "battle_slot.h"
#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinPlaceOrRepositionUnitArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern BattleSlot *Unit_GetProperty(s32 unit, s32 propertyId);
extern void Unit_SetBattleDirectionIfAllowed(s32 unit, s32 direction);
extern void UnitActor_SyncBattleSlotDirectionAndPlacement(s32 unit);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *actorManager, s32 unit);
extern void Unit_PlaceInBattle(s32 unit, s32 tileX, s32 tileY, s32 direction);
extern void *UnitActor_GetOrCreateDefault(u8 *actorManager, s32 unit);
extern void UnitActor_SetAlpha(void *actor, s32 alpha);
s32 ScriptBuiltin_PlaceOrRepositionUnit(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    s32 unit, tileX, tileY, direction, finalAlpha, alphaStep;
    s32 id;
    void *actor;
    s32 alpha, t;
    BattleSlot *battleSlot;
    ScriptVm_ReadArguments(self, gScriptBuiltinPlaceOrRepositionUnitArgumentFormat, &unit, &tileX, &tileY, &direction, &finalAlpha, &alphaStep);
    id = unit;
    if (id == 0) {
        self->intResult = 0;
        goto out;
    }
    if (UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, id) != 0) {
        battleSlot = Unit_GetProperty(unit, 1);
        battleSlot->tileX = tileX;
        battleSlot->tileY = tileY;
        Unit_SetBattleDirectionIfAllowed(unit, (u8)direction);
        UnitActor_SyncBattleSlotDirectionAndPlacement(unit);
        t = 1;
    w1:
        if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, unit) == 0) {
            Battle_GetContext()->task->yield(t);
            goto w1;
        }
    } else {
        Unit_PlaceInBattle(unit, (u8)tileX, (u8)tileY, (u8)direction);
        actor = UnitActor_GetOrCreateDefault((u8 *)&Battle_GetContext()->actorManager, unit);
        UnitActor_SetAlpha(actor, 1);
        t = 1;
    w2:
        if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, unit) == 0 || (u32)Battle_GetContext()->spriteResourceCache.pendingLoads != 0) {
            Battle_GetContext()->task->yield(t);
            goto w2;
        }
        alpha = t = 1;
        for (;;) {
            alpha += alphaStep;
            if (finalAlpha <= alpha) break;
            UnitActor_SetAlpha(actor, (u8)alpha);
            Battle_GetContext()->task->yield(t);
        }
        UnitActor_SetAlpha(actor, (u8)finalAlpha);
    }
    self->intResult = 1;
out:
    return 2;
}
