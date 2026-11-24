#include "types.h"
void UnitActor_SetPositionSource(u8 *actor, u32 positionSource) { *(u32 *)(actor + 0x70) = positionSource; }
