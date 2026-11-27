#include "types.h"

void MenuWidget_SetMaskedIconListScrollOffset(u8 *p, s32 a, s32 b)
{
    if (p == 0) {
        return;
    }
    *(s16 *)(p + 0x1c) = a;
    *(s16 *)(p + 0x1e) = b;
    *(s16 *)(p + 0x94) = -a;
    *(s16 *)(p + 0x98) = *(s16 *)(p + 0x94) + 0x100;
    *(s16 *)(p + 0x96) = -b;
    *(s16 *)(p + 0x9a) = *(s16 *)(p + 0x96) + 0xc0;
}
