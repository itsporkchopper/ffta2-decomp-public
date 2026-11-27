#include "types.h"

u32 MenuWidget_TryGetIndexedMessageResult(u8 *a, u8 *out)
{
    u8 v = a[0x87];
    if (v == 0) {
        return 0;
    }
    out[0] = v;
    *(u16 *)(out + 2) = (a + a[0x86])[0x88];
    return 1;
}
