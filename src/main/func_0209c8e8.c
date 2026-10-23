#include "types.h"
extern const u32 data_0211a340[][2];
extern const u32 data_0211a33c[][2];
s32 func_0209c8e8(u8 *p, u32 k)
{
    u8 *q = p;
    u32 id;
    do {
        id = (u16)(q[0] | (q[1] << 8));
        q += data_0211a33c[id][0];
    } while (k != data_0211a340[id][0]);
    return q - p;
}
