#include "types.h"

void UiSequence_AppendCommand(u8 *o, u8 t, u32 v)
{
    (*(u8 **)(o + 0x9c))[o[0xa0] * 8] = t;
    *(u32 *)(*(u8 **)(o + 0x9c) + o[0xa0] * 8 + 4) = v;
    o[0xa0] = o[0xa0] + 1;
}
