#include "types.h"
typedef struct {
    u8 pad0[0x1b4];
    u32 f1b4, f1b8, f1bc;
    u8 pad1[4];
    u8 b1c4, b1c5, b1c6, b1c7;
    u8 pad2[8];
    u32 f1d0;
    u8 pad3[0x18];
    u8 b1ec_0 : 1;
    u8 b1ec_rest : 7;
    u8 b1ed, b1ee, b1ef, b1f0;
    u8 pad4[1];
    u16 h1f2;
    u8 pad5[0x10];
    u32 f204, f208;
    u8 pad6[8];
    u32 f214, f218;
} R;
typedef struct { u32 a, b, c; } O;
typedef struct { u8 b0; u8 p1[3]; u16 h4; u8 rest[0x246]; } S1;
typedef struct { u8 b0; u8 b1; u8 p[2]; u32 w4; u8 rest[0x224]; } S2;
extern struct {
    u8 pad[0x200];
    u32 n;
} gEfxCommonFirstHandleKey;
extern void MI_CpuFill8(void *, u32, u32);
extern u32 Efx_FindResourceGroup(void *);
extern R *Efx_CreateInstance(void *);
extern O *EfxCommon_AcquireHandleEntry(u32);
extern void Efx_ReleaseInstance(void *);

u32 EfxCommon_CreateInstanceHandle(u32 a, u32 b, u32 c)
{
    S2 s2;
    S1 s1;
    R *r;
    u32 h;
    O *o;
    MI_CpuFill8(&s2, 0, 0x22c);
    s2.b0 = 2;
    s2.b1 = 1;
    s2.w4 = (++gEfxCommonFirstHandleKey.n & 0x0fffffff) | 0x20000000;
    s1.b0 = 2;
    for (;;) {
        s1.h4 = 0;
        h = Efx_FindResourceGroup(&s1);
        if (h != 0) break;
        a = 0;
    }
    r = Efx_CreateInstance(&s2);
    if (r == 0) goto fail;
    o = EfxCommon_AcquireHandleEntry(a);
    if (o == 0) {
        Efx_ReleaseInstance(r);
        goto fail;
    }
    o->c = (u32)r;
    o->a = s2.w4;
    o->b = 0;
    ((u8 *)o)[0xc] = a;
    r->b1ef = 0;
    r->f1b4 = 0x1000;
    r->f1b8 = 0x1000;
    r->f1bc = 0x1000;
    r->b1c4 = 0x1f;
    r->b1c5 = 0x1f;
    r->b1c6 = 0x1f;
    r->b1c7 = 0x1f;
    r->f1d0 = h;
    r->b1ed = 2;
    r->b1ee = 1;
    r->b1ec_0 = 1;
    r->h1f2 |= 0x100;
    r->b1f0 = a;
    r->f204 = 0;
    r->f208 = 0;
    r->f214 = b;
    r->f218 = c;
    return o->a;
fail:
    return 0;
}
