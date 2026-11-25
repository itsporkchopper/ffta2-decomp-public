#include "types.h"

extern void Wireless_GetSharedData(s32 i);

void Wireless_GetParentSharedData(void)
{
    Wireless_GetSharedData(0);
}
