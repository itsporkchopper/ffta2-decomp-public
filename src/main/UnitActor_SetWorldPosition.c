#include "types.h"
void UnitActor_SetWorldPosition(u8 *o, s16 a, s16 b, s16 c) { *(s16 *)(o + 0x30) = a; *(s16 *)(o + 0x32) = b; *(s16 *)(o + 0x34) = c; }
