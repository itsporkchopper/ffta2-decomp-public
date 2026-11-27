#include "types.h"

void *Battle_GetCurrentAiActionList(u8 *a)
{
    return a + 0x20e8 + *(u16 *)(a + 0x72) * 0x6c08;
}
