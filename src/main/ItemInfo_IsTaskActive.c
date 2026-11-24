#include "types.h"

extern struct { u8 pad[0x20]; s32 taskActive; } gItemInfoState;

s32 ItemInfo_IsTaskActive(void)
{
    return gItemInfoState.taskActive;
}
