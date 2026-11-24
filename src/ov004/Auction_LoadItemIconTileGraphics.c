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

extern u8 gAuction[];
extern u8 *func_020e89a0(void);
extern s32 func_020e8a70(s32);
extern u8 *Mem_AllocFromHeap(s32, s32, s32, s32);
extern s32 ItemIcon_StartTextureRead(void *, u32);
extern s32 ItemIcon_PollLoads(void);
extern void func_02085c0c(void *, void *, s32, s32, s32, s32, s32);
extern void memcpy(void *, void *, s32);
extern void Mem_Free(void *);
extern u8 *data_ov004_0213e0c8_p;

void Auction_LoadItemIconTileGraphics(Arg *arg, s32 idx)
{
    s32 k;
    s32 r;
    s32 n;
    u8 *d;
    u8 *blk;
    u8 buf[0x80];
    d = func_020e89a0();
    if (func_020e8a70(idx) == 0) return;
    blk = Mem_AllocFromHeap(6, 0x200, 3, 1);
    n = 0;
    k = n;
    goto c;
b:
    {
        s8 *row = (s8 *)(d + (u32)idx * 5u);
        s32 ch = (row + k)[0x74];
        if (ch == 0) goto done;
        r = ItemIcon_StartTextureRead(buf, *(u16 *)(d + ch * 2 + 0x2c));
w:
        if (ItemIcon_PollLoads() == 0) {
            arg->cb(1);
            goto w;
        }
        ((*(u8 **)(gAuction + 8)) + n)[0x8d98] = r + 0xd;
        func_02085c0c(blk + n * 0x80, buf, 0, 3, 0x10, 0x10, 0);
        n++;
        k++;
    }
c:
    if (k < 5) goto b;
done:
    memcpy(*(u8 **)(*(u8 **)gAuction + 0x3c) + 0x6000, blk, 0x200);
    Mem_Free(blk);
}
