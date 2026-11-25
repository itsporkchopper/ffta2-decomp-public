#include "types.h"

extern u32 sErrCode;

u32 WirelessManager_GetLastError(void)
{
    return sErrCode;
}
