#include "types.h"
extern s32 Wireless_GetSleepHandshakeState(void);
BOOL Wireless_IsSleepDisconnectAcknowledged(void)
{
    return Wireless_GetSleepHandshakeState() == 2;
}
