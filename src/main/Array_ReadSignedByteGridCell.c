#include "types.h"

typedef struct { u8 pad[8]; u8 w; } M;

s8 Array_ReadSignedByteGridCell(M *m, s8 *buf, u32 x, u32 y)
{
    return buf[(u16)(m->w * y + x)];
}
