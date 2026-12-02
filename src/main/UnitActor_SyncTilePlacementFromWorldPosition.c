#include "types.h"
#include "unit_actor.h"
typedef struct { u8 pad[8]; u8 tileX; u8 tileY; } BattleSlotTilePosition;
extern void UnitActor_SyncTilePlacement(UnitActor *actor);
void UnitActor_SyncTilePlacementFromWorldPosition(UnitActor *actor)
{
    BattleSlotTilePosition *battleSlot = *(BattleSlotTilePosition **)actor->unit;
    battleSlot->tileX = actor->worldX / 32;
    battleSlot->tileY = actor->worldZ / 32;
    UnitActor_SyncTilePlacement(actor);
}
