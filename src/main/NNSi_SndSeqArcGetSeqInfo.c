#include "types.h"

typedef struct { s32 w0; u32 w4; u32 w8; } E;

E *NNSi_SndSeqArcGetSeqInfo(u8 *a, s32 b)
{
    E *e;
    if (b < 0) {
        return 0;
    }
    if ((u32)b >= *(u32 *)(a + 0x1c)) {
        return 0;
    }
    e = (E *)(a + 0x20) + b;
    if (e->w0 == -1) {
        return 0;
    }
    return e;
}
