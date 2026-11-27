#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; s32 f10; } S;
typedef struct { u32 pad[2]; S *s; void (*cb)(int); } A;

extern int Auction_CreateAndStartEffect(int, int);
extern int Thread_CallWithTemporaryStack(void *, void *, int, int, void *, int, int);
extern void MTX_Identity43_(void *);
extern void MTX_TransApply43(void *, void *, int, int, int);
extern void MTX_ScaleApply43(void *, void *, int, int, int);
extern int Efx_GetHandleStatus(int);

void Auction_RunBidderSlotEffectTask(A *arg)
{
    u8 mat[48];
    int y;
    int x;
    int k;
    u8 *m;
    S *s;
    int h;
    int one;
    int f0;
    int f4;
    s = arg->s;
    h = Thread_CallWithTemporaryStack(Auction_CreateAndStartEffect, gAuction.p + 0x198 + 0xc00, 0x2000, s->fc, mat, 0, 0);
    f0 = (s32)((u32)s->f0 << 12);
    f4 = (s32)((u32)s->f4 << 12);
    for (;;) {
        one = 1; m = mat; k = -100;
        x = f0 / 100;
        y = (s32)(0u - (u32)f4) / 100;
        MTX_Identity43_(m);
        MTX_TransApply43(m, m, x, y, k);
        MTX_ScaleApply43(m, m, 0x1000, 0x1000, 0x1000);
        if (Efx_GetHandleStatus(h) == 0) break;
        arg->cb(one);
    }
    s->f8 = 0;
    if (s->fc == 2) {
        s32 n = s->f10;
        u8 *c = (u8 *)(n * 0x118);
        int v;
        c = *(u8 **)((s32)gAuction.p + 0x120 + (s32)c);
        v = *c + 1;
        if (v > 0xff) v = 0xff;
        *c = v;
    }
}
