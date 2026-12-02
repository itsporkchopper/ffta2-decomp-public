#include "types.h"
#include "unit_actor.h"
extern void UnitActor_GetTilePosition(void *actor, u8 *tileXOut, u8 *tileYOut);
void UnitActor_GetEffectiveTilePosition(UnitActor *actor, u8 *tileXOut, u8 *tileYOut)
{
    if (actor->positionSource != 0) {
        *tileXOut = ((SpriteInstance *)actor->positionSource)->worldX / 32;
        *tileYOut = ((SpriteInstance *)actor->positionSource)->worldZ / 32;
    } else {
        UnitActor_GetTilePosition(actor, tileXOut, tileYOut);
    }
}
