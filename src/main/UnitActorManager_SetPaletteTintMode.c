#include "types.h"

void UnitActorManager_SetPaletteTintMode(u8 *actorManager, u8 paletteTintMode)
{
    *(u8 *)(actorManager + 0x26ac) = paletteTintMode;
}
