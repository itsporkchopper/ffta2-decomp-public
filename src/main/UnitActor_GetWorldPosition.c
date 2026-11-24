#include "types.h"
void UnitActor_GetWorldPosition(u8 *actor, s16 *worldXOut, s16 *worldHeightOut, s16 *worldZOut)
{
    *worldXOut = *(s16 *)(actor + 0x30);
    *worldHeightOut = *(s16 *)(actor + 0x32);
    *worldZOut = *(s16 *)(actor + 0x34);
}
