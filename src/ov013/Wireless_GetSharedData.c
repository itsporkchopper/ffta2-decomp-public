#include "types.h"

typedef struct { u8 b[0x20]; } T;
extern T gWirelessSharedData[];

T *Wireless_GetSharedData(s32 i)
{
    return &gWirelessSharedData[i];
}
