#include "types.h"

void UiSequence_RequestAdvance(u8 *o)
{
    if (o != 0) *(u32 *)(o + 0xa8) |= 2;
}
