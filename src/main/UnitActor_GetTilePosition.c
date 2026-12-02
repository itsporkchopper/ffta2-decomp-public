#include "types.h"
#include "unit_actor.h"
void UnitActor_GetTilePosition(UnitActor *actor, u8 *tileXOut, u8 *tileYOut)
{
    *tileXOut = actor->worldX / 32;
    *tileYOut = actor->worldZ / 32;
}
