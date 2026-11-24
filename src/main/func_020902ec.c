#include "types.h"
typedef struct { u8 p0[0xf4]; void *fF4; } G;
typedef struct { u32 f0; u32 f4; } E;
extern G *data_0212eea8;
extern s32 Map_IsTileDataReady();
extern E *func_0208b124();
BOOL func_020902ec(u8 *out, s32 a, s32 b)
{
    E *e;
    if (Map_IsTileDataReady() == 0) return 0;
    e = func_0208b124(data_0212eea8->fF4, a, b);
    if (e == 0) return 0;
    out[0] = 0;
    if ((e->f4 & 0x40) == 0) return 0;
    out[0] = 1;
    if (e->f4 & 0x100) out[0] = 2;
    out[1] = 0;
    if (e->f4 & 0x80) out[1] = 3;
    return 1;
}
