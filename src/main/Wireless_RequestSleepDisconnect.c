#include "types.h"
extern s8 data_02129a68[];
void Wireless_RequestSleepDisconnect(void)
{
    if (data_02129a68[4] == 0) data_02129a68[4] = 1;
}
