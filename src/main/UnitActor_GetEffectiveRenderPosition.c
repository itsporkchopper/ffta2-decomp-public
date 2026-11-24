#include "types.h"
typedef struct { u16 a, b; } Pt;
void UnitActor_GetEffectiveRenderPosition(u8 *actor, u8 *projectedPositionOut)
{
    u8 *positionSource = *(u8 **)(actor + 0x70);
    if (positionSource != 0) {
        *(Pt *)projectedPositionOut = *(Pt *)(positionSource + 0x20);
        *(u16 *)(projectedPositionOut + 4) = *(u16 *)(positionSource + 0x24);
        return;
    }
    *(Pt *)projectedPositionOut = *(Pt *)(actor + 0x3c);
    *(u16 *)(projectedPositionOut + 4) = *(u16 *)(actor + 0x40);
}
