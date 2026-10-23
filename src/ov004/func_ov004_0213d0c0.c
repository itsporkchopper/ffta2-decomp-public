#include "types.h"
#pragma opt_propagation off

typedef struct { u8 pad0[0x68]; s32 sel; u8 pad1[0x114-0x6c]; u8 *arr[8]; } D;
typedef struct { u8 *p; u32 b; D *d; } G;
extern G data_ov004_0213e0c8;
extern void func_ov004_02134510(s32);

void func_ov004_0213d0c0(s32 idx)
{
    D *d = data_ov004_0213e0c8.d;
    u8 **a = (u8 **)((u8 *)d + 0x114);
    u8 *e = a[idx];
    if (e == 0) return;
    if (*e != 0) {
        if (d->sel == idx) return;
        d->sel = idx;
        func_ov004_02134510(8);
    } else {
        if (d->sel == 4) return;
        d->sel = 4;
        func_ov004_02134510(0xb);
    }
}
