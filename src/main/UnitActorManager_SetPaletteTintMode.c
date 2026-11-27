#include "types.h"

void UnitActorManager_SetPaletteTintMode(u8 *o, u8 v)
{
    *(u8 *)(o + 0x26ac) = v;
}
