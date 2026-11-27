#include "types.h"
extern void Wireless_SetSleepHandshakeState(s32 v);
void Wireless_MarkSleepResume(void)
{
    Wireless_SetSleepHandshakeState(3);
}
