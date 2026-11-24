#include "types.h"

extern struct { u8 pad[0x38]; s32 f38; } gItemInfoState;

void ItemInfo_RequestRefresh(void)
{
    gItemInfoState.f38 = 1;
}
