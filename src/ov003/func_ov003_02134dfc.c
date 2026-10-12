#include "types.h"

typedef struct { u8 pad[0xec]; s32 ex; s32 ey; } G;
extern G *data_ov003_0213f0a0;

u32 func_ov003_02134dfc(s32 a, s32 b)
{
    u32 r = 1;
    if (data_ov003_0213f0a0->ex < a) {
        data_ov003_0213f0a0->ex += 0x2000;
        if (data_ov003_0213f0a0->ex >= a) {
            data_ov003_0213f0a0->ex = a;
        } else {
            r = 0;
        }
    } else {
        data_ov003_0213f0a0->ex -= 0x2000;
        if (data_ov003_0213f0a0->ex <= a) {
            data_ov003_0213f0a0->ex = a;
        } else {
            r = 0;
        }
    }
    if (data_ov003_0213f0a0->ey < b) {
        data_ov003_0213f0a0->ey += 0x2000;
        if (data_ov003_0213f0a0->ey >= b) {
            data_ov003_0213f0a0->ey = b;
        } else {
            r = 0;
        }
    } else {
        data_ov003_0213f0a0->ey -= 0x2000;
        if (data_ov003_0213f0a0->ey <= b) {
            data_ov003_0213f0a0->ey = b;
        } else {
            r = 0;
        }
    }
    return r;
}
