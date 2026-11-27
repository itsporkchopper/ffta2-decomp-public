#include "types.h"
extern s8 data_02129a68[];
s32 Wireless_GetSleepHandshakeState(void)
{
    return data_02129a68[4];
}
