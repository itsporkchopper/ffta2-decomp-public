#include "types.h"
void UnitActor_SetWorldPosition(u8 *actor, s16 worldX, s16 worldHeight, s16 worldZ) { *(s16 *)(actor + 0x30) = worldX; *(s16 *)(actor + 0x32) = worldHeight; *(s16 *)(actor + 0x34) = worldZ; }
