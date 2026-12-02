#include "types.h"

extern struct { u8 pad[0x38]; s32 fullRefreshRequested; } gItemInfoState;

void ItemInfo_RequestRefresh(void)
{
    gItemInfoState.fullRefreshRequested = 1;
}
