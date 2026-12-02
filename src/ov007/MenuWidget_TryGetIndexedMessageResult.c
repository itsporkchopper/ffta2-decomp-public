#include "types.h"

u32 MenuWidget_TryGetIndexedMessageResult(u8 *host, u8 *resultOut)
{
    u8 resultCode = host[0x87];
    if (resultCode == 0) {
        return 0;
    }
    resultOut[0] = resultCode;
    *(u16 *)(resultOut + 2) = (host + host[0x86])[0x88];
    return 1;
}
