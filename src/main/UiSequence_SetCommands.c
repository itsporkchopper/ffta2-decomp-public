#include "types.h"

void UiSequence_SetCommands(u8 *object, u32 commandAddress, u8 n)
{
    *(u32 *)(object + 0x9c) = commandAddress;
    object[0xa0] = n;
}
