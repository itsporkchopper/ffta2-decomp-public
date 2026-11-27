#include "types.h"

extern u32 MenuWidget_TryGetIndexedMessageResult(u8 *a, u8 *out);

u32 MenuWidget_TryGetIndexedMessageHostResult(u8 *a, u8 *out)
{
    if (a == 0) {
        return 0;
    }
    if (a[0x7c] != 0x12) {
        return 0;
    }
    return MenuWidget_TryGetIndexedMessageResult(a, out);
}
