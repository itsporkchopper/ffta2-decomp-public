#include "types.h"

u32 MenuWidget_GetContentStringColumnBaseIndex(u8 *a)
{
    s16 *p;
    if (a == 0) {
        return 0;
    }
    p = *(s16 **)(a + 0x3e4);
    if (p == 0) {
        return 0;
    }
    if (p != 0) {
        p = (s16 *)(p[0x9e / 2] * p[0xa6 / 2] + (p[0xa8 / 2] + p[0xa2 / 2]));
    }
    return (u8)(u32)p;
}
