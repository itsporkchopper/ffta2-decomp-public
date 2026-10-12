#include "types.h"
typedef struct { s32 x, y, z, w; } V4;
extern V4 *func_ov000_01fff110(V4 *, s32);

V4 *func_ov000_01fff638(V4 *v, s32 k)
{
    func_ov000_01fff110(v, k);
    func_ov000_01fff110(v + 1, k);
    func_ov000_01fff110(v + 2, k);
    return (V4 *)((u8 *)v + 0x34);
}
