#include "types.h"
extern void UnitActor_GetTilePosition(void *o, u8 *a, u8 *b);
void UnitActor_GetEffectiveTilePosition(u8 *o, u8 *a, u8 *b)
{
    if (*(u8 **)(o + 0x70) != 0) {
        *a = *(s16 *)(*(u8 **)(o + 0x70) + 0x14) / 32;
        *b = *(s16 *)(*(u8 **)(o + 0x70) + 0x18) / 32;
    } else {
        UnitActor_GetTilePosition(o, a, b);
    }
}
