#include "battle_context.h"
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern u32 BattleMapObject_HasEligibleFootprintInteraction(u32 mapObjectContext, u32 anchorTileX, u32 anchorTileY, u32 unit);
extern u8 *Battle_ReserveStateChangeOrTileInteractionRecord(u32 resultWorkContext);
extern u32 List_Append(u32 head, u8 *node);
typedef struct { u8 pad[0x14]; u32 pendingTileInteractionList; } QueuedInteractionWorkContextPrefixView;
void Battle_QueueUnitTileInteractions(BattleContext *battleContext, QueuedInteractionWorkContextPrefixView *resultWorkContext, u32 unit)
{
    u8 x = Unit_GetBattleSlotProperty(unit, 0x2e);
    u8 y = Unit_GetBattleSlotProperty(unit, 0x2f);
    u8 *queuedInteraction;
    if (BattleMapObject_HasEligibleFootprintInteraction((u32)battleContext->mapObjectManager, x, y, unit) == 0) return;
    queuedInteraction = Battle_ReserveStateChangeOrTileInteractionRecord((u32)resultWorkContext);
    *(u32 *)(queuedInteraction + 0x10) = unit;
    resultWorkContext->pendingTileInteractionList = List_Append(resultWorkContext->pendingTileInteractionList, queuedInteraction);
}
