#include "types.h"

extern u32 MenuWidget_TryGetIndexedMessageResult(u8 *host, u8 *resultOut);

u32 MenuWidget_TryGetIndexedMessageHostResult(u8 *host, u8 *resultOut)
{
    if (host == 0) {
        return 0;
    }
    if (host[0x7c] != 0x12) {
        return 0;
    }
    return MenuWidget_TryGetIndexedMessageResult(host, resultOut);
}
