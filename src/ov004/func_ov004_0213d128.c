#include "types.h"

typedef struct { u8 pad0[0x68]; s32 sel; u8 pad1[0xcc-0x6c]; s32 lim; u8 pad2[0x96d-0xd0]; s8 cur; } D;
typedef struct { u8 *p; u32 b; D *d; } G;
extern G data_ov004_0213e0c8;
extern void func_ov004_0213d0c0(s32);
extern void func_ov004_02134510(s32);

void func_ov004_0213d128(u32 a, u32 b)
{
    D *d = data_ov004_0213e0c8.d;
    u32 m;
    if (d->cur >= d->lim) return;
    m = a | b;
    if (m & 1) {
        func_ov004_0213d0c0(2);
        return;
    }
    if (m & 2) {
        func_ov004_0213d0c0(1);
        return;
    }
    if (m & 0x400) {
        func_ov004_0213d0c0(3);
        return;
    }
    if (m & 0x800) {
        func_ov004_0213d0c0(0);
        return;
    }
    if (m & 0x100) {
        if (d->sel == 4 && !(a & 0x100)) return;
        d->sel = 4;
        func_ov004_02134510(8);
    }
}
