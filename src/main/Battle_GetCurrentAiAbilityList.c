#include "types.h"

void *Battle_GetCurrentAiAbilityList(u8 *a)
{
    return a + 0xf8f8 + *(u16 *)(a + 0x72) * 0x388;
}
