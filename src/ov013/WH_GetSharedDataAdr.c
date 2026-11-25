#include "types.h"

extern s32 WM_GetSharedDataAddress(void *a, void *b, u32 c);
extern u8 gWhDataSharingInfo[];
extern u8 gWirelessSharedDataSet[];

s32 WH_GetSharedDataAdr(u32 a)
{
    return WM_GetSharedDataAddress(gWhDataSharingInfo, gWirelessSharedDataSet, a);
}
