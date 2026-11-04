#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

typedef struct {
    s32 p0, p4, p8;
    void (*cb)(s32);
} Arg;

typedef struct {
    u8 pad0[0x2c];
    u16 w2c[1];
} S;

extern u8 data_ov004_0213e0c8[];
extern u8 *func_020e89a0(void);
extern s32 func_020e8a70(s32);
extern u8 *func_0201f134(s32, s32, s32, s32);
extern s32 func_020a506c(void *, u32);
extern s32 func_020a5178(void);
extern void func_02085c0c(void *, void *, s32, s32, s32, s32, s32);
extern void func_02011e04(void *, void *, s32);
extern void func_0201f188(void *);
extern u8 *data_ov004_0213e0c8_p;

void func_ov004_0213dc64(Arg *arg, s32 idx)
{
    s32 k;
    s32 r;
    s32 n;
    u8 *d;
    u8 *blk;
    u8 buf[0x80];
    d = func_020e89a0();
    if (func_020e8a70(idx) == 0) return;
    blk = func_0201f134(6, 0x200, 3, 1);
    n = 0;
    k = n;
    goto c;
b:
    {
        s8 *row = (s8 *)(d + (u32)idx * 5u);
        s32 ch = (row + k)[0x74];
        if (ch == 0) goto done;
        r = func_020a506c(buf, *(u16 *)(d + ch * 2 + 0x2c));
w:
        if (func_020a5178() == 0) {
            arg->cb(1);
            goto w;
        }
        ((*(u8 **)(data_ov004_0213e0c8 + 8)) + n)[0x8d98] = r + 0xd;
        func_02085c0c(blk + n * 0x80, buf, 0, 3, 0x10, 0x10, 0);
        n++;
        k++;
    }
c:
    if (k < 5) goto b;
done:
    func_02011e04(*(u8 **)(*(u8 **)data_ov004_0213e0c8 + 0x3c) + 0x6000, blk, 0x200);
    func_0201f188(blk);
}
