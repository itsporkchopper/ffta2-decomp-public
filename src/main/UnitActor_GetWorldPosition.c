#include "types.h"
void UnitActor_GetWorldPosition(u8 *o, s16 *a, s16 *b, s16 *c)
{
    *a = *(s16 *)(o + 0x30);
    *b = *(s16 *)(o + 0x32);
    *c = *(s16 *)(o + 0x34);
}
