#include "types.h"
typedef struct { s32 x, y, z, w; } V4;
extern V4 *Curve_RelocateChannelTables(V4 *, s32);

V4 *Curve_RelocateVectorTables(V4 *v, s32 k)
{
    Curve_RelocateChannelTables(v, k);
    Curve_RelocateChannelTables(v + 1, k);
    Curve_RelocateChannelTables(v + 2, k);
    return (V4 *)((u8 *)v + 0x34);
}
