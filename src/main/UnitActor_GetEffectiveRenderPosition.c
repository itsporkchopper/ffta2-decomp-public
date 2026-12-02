#include "unit_actor.h"
typedef struct { u16 xBits, yBits; } ProjectedXYBits;
void UnitActor_GetEffectiveRenderPosition(UnitActor *actor, u8 *projectedPositionOut)
{
    SpriteInstance *positionSource = actor->positionSource;
    if (positionSource != 0) {
        *(ProjectedXYBits *)projectedPositionOut = *(ProjectedXYBits *)&positionSource->projectedXBits;
        *(u16 *)(projectedPositionOut + 4) = positionSource->projectedZBits;
        return;
    }
    *(ProjectedXYBits *)projectedPositionOut = *(ProjectedXYBits *)&actor->unk_3c;
    *(u16 *)(projectedPositionOut + 4) = actor->unk_40;
}
