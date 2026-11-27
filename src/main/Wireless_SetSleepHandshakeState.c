#include "types.h"
extern s8 data_02129a68[];
void Wireless_SetSleepHandshakeState(s8 v)
{
    data_02129a68[4] = v;
}
