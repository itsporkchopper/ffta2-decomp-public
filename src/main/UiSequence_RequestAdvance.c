#include "types.h"

void UiSequence_RequestAdvance(u8 *requestAddress)
{
    if (requestAddress != 0) *(u32 *)(requestAddress + 0xa8) |= 2;
}
