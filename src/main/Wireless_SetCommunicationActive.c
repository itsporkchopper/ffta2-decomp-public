#include "types.h"
extern u8 data_02129a68[];
void Wireless_SetCommunicationActive(u8 v)
{
    data_02129a68[1] = v;
}
