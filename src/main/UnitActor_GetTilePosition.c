#include "types.h"
void UnitActor_GetTilePosition(u8 *o, u8 *a, u8 *b)
{
    *a = *(s16 *)(o + 0x30) / 32;
    *b = *(s16 *)(o + 0x34) / 32;
}
