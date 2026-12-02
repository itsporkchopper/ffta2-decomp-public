#include "battle_action.h"
#include "battle_context.h"
#include "script_vm.h"

extern const char gBattleVisualFindActionUnitAtTileArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *actionResultNode);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(BattleActionResult *actionResultNode, BattleUnitResult *unitResultNode);
extern u32 UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern void UnitActor_GetEffectiveTilePosition(u32 actor, u8 *tileXOut, u8 *tileYOut);

u32 BattleVisual_FindActionUnitAtTileNative(ScriptVm *vmContext, BattleActionResult *actionResultNode)
{
    u8 tileX, tileY;
    s32 targetTileX, targetTileY;
    BattleUnitResult *unitResultNode;
    ScriptVm_ReadArguments(vmContext, gBattleVisualFindActionUnitAtTileArgumentFormat, &targetTileX, &targetTileY);
    unitResultNode = Battle_GetPrimaryActionUnitList(actionResultNode);
    goto cond;
    body:
    {
        u32 actor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unitResultNode->unit);
        if (actor != 0) {
            UnitActor_GetEffectiveTilePosition(actor, &tileX, &tileY);
            if (tileX == targetTileX && tileY == targetTileY) return unitResultNode->unit;
        }
        unitResultNode = Battle_GetNextActionUnitEntry(actionResultNode, unitResultNode);
    }
    cond:
    if (unitResultNode != 0) goto body;
    return 0;
}
