#include "types.h"

typedef struct { u8 pad[8]; u8 w; } M;

void Array_WriteSignedByteGridCell(M *m, s8 *buf, u32 x, u32 y, s8 v, u32 add)
{
    if (add) {
        u16 i = m->w * y + x;
        buf[i] += v;
    } else {
        buf[(u16)(m->w * y + x)] = v;
    }
}
