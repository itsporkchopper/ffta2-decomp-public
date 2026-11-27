#include "types.h"

void UiWindow_QueueTextMessageId(u8 *o, u16 v)
{
    if (o == 0) return;
    if (o[0x80] == 0x80 && *(s32 *)(o + 0xf4) == -1) {
        u32 n = o[0xd0];
        if (n < 0x10) {
            *(u16 *)(o + 0xd2 + n * 2) = v;
            o[0xd0] = o[0xd0] + 1;
        }
    }
}
