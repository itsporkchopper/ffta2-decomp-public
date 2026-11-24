#include "types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[2];
    u32 w4;
    u8 pad8[0x1b4 - 8];
    u32 w1b4;
    u32 w1b8;
    u32 w1bc;
    u8 pad1c0[4];
    u8 b1c4;
    u8 b1c5;
    u8 b1c6;
    u8 b1c7;
    u8 pad1c8[8];
    u32 w1d0;
    u8 pad1d4[0x1ec - 0x1d4];
    u8 flag : 1;
    u8 pad1ec : 7;
    u8 pad1ed[0x22c - 0x1ed];
} X;

typedef struct {
    u32 f0;
    u32 f4;
    X *f8;
    u8 fc;
} P;

typedef struct {
    u8 b0;
    u8 pad1;
    u16 pad2;
    u16 h4;
    u8 pad6[0x24c - 6];
} B;

extern struct {
    u8 e[0x200];
    s32 n;
} data_02127d0c;

extern void Mem_SetAllocMode(u32);
extern void Mem_ResetAllocMode(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern u32 Efx_FindResourceGroup(void *);
extern X *Efx_CreateInstance(void *);
extern void Efx_ReleaseInstance(void *);
extern P *EfxCommon_AcquireHandleEntry(u32);

u32 EfxCommon_CreateInstance(u8 a, void *src, u32 size, u8 d)
{
    X *x;
    P *p;
    u32 r7;
    X x2;
    B b;

    Mem_SetAllocMode(6);
    MI_CpuFill8(&x2, 0, 0x22c);
    x2.b0 = 2;
    x2.b1 = 1;
    data_02127d0c.n = data_02127d0c.n + 1;
    x2.w4 = (data_02127d0c.n & 0x0fffffff) | 0x20000000;
    b.b0 = 2;
    for (;;) {
        b.h4 = 0;
        r7 = Efx_FindResourceGroup(&b);
        if (r7 != 0) break;
        d = 0;
    }
    x = Efx_CreateInstance(&x2);
    if (x == 0) goto fail;
    p = EfxCommon_AcquireHandleEntry(d);
    if (p == 0) {
        Efx_ReleaseInstance(x);
        goto fail;
    }
    p->f8 = x;
    p->f0 = x2.w4;
    p->f4 = 0;
    p->fc = d;
    *(u8 *)((u8 *)x + 8) = a;
    if (src == 0) {
        *(u8 *)((u8 *)x + 0x10) = a;
        size = 1;
    } else {
        MI_CpuCopy8(src, (u8 *)x + 0x10, size);
    }
    *(u8 *)((u8 *)x + 0x1ef) = size;
    x->w1b4 = 0x1000;
    x->w1b8 = 0x1000;
    x->w1bc = 0x1000;
    x->b1c4 = 0x1f;
    x->b1c5 = 0x1f;
    x->b1c6 = 0x1f;
    x->b1c7 = 0x1f;
    x->w1d0 = r7;
    *(u8 *)((u8 *)x + 0x1ed) = 2;
    *(u8 *)((u8 *)x + 0x1ee) = 1;
    x->flag = 1;
    *(u16 *)((u8 *)x + 0x1f2) |= 0x100;
    *(u8 *)((u8 *)x + 0x1f0) = d;
    *(u32 *)((u8 *)x + 0x204) = 0;
    *(u32 *)((u8 *)x + 0x208) = 0;
    *(u32 *)((u8 *)x + 0x214) = 0;
    *(u32 *)((u8 *)x + 0x218) = 0;
    Mem_ResetAllocMode();
    return p->f0;
fail:
    Mem_ResetAllocMode();
    return 0;
}
