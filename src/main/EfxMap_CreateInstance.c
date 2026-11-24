#include "types.h"

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[0x1b4 - 9];
    s32 f1b4, f1b8, f1bc;
    u8 pad1c0[4];
    u8 c4, c5, c6, c7;
    u8 pad1c8[8];
    u32 f1d0;
    u8 pad1d4[0x1ec - 0x1d4];
    u8 f1ec_0 : 1;
    u8 f1ed;
    u8 f1ee;
    u8 f1ef;
    u8 f1f0;
    u8 pad1f1;
    u16 nib : 4;
    u16 mid : 4;
    u16 b8 : 1;
    u8 pad1f4[0x204 - 0x1f4];
    u32 f204, f208;
    u8 pad20c[8];
    u32 f214, f218;
} Obj;

typedef struct {
    u32 id;
    u32 f4;
    u32 f8;
    Obj *fc;
    u8 pad10[8];
    s8 f18;
    u8 pad19[3];
} Slot;

typedef struct {
    u8 a;
    u8 b;
    u8 pad2[2];
    u32 d;
    u8 rest[0x22c - 8];
} Req;

extern Slot data_02127f28[8];
extern void func_02036c8c(u32);
extern void Mem_SetAllocMode(u32);
extern void func_02036c9c(void);
extern void Mem_ResetAllocMode(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern Obj *Efx_CreateInstance(Req *);

#pragma opt_strength_reduction off
u32 EfxMap_CreateInstance(u8 a, void *b, s32 c, u32 d)
{
    s32 i;
    Obj *o;
    Slot *s;
    Req req;

    func_02036c8c(2);
    Mem_SetAllocMode(4);
    i = 0;
    goto c;
bd:
    s = &data_02127f28[i];
    if (s->id == 0) {
        func_02036c9c();
        Mem_ResetAllocMode();
        return 0;
    }
    if (s->id == d) goto found;
    i++;
c:
    if (i < 8) goto bd;
found:
    if (i == 8) {
        func_02036c9c();
        Mem_ResetAllocMode();
        return 0;
    }
    if (s->f18 < 5) {
        func_02036c9c();
        Mem_ResetAllocMode();
        return 0;
    }
    MI_CpuFill8(&req, 0, 0x22c);
    req.a = 3;
    req.b = 1;
    req.d = d;
    o = Efx_CreateInstance(&req);
    if (o != 0) {
    s->fc = o;
    s->f18 = 6;
    o->f8 = a;
    if (c > 0) MI_CpuCopy8(b, (u8 *)o + 0x10, c);
    o->f1ef = c;
    o->f1b4 = 0x1000;
    o->f1b8 = 0x1000;
    o->f1bc = 0x1000;
    o->c4 = 0x1f;
    o->c5 = 0x1f;
    o->c6 = 0x1f;
    o->c7 = 0x1f;
    o->f1d0 = s->f8;
    o->f1ed = 2;
    o->f1ee = 1;
    o->f1ec_0 = 1;
    o->b8 = 1;
    o->f1f0 = 1;
    o->f204 = 0;
    o->f208 = 0;
    o->f214 = 0;
    o->f218 = 0;
    func_02036c9c();
    Mem_ResetAllocMode();
    return s->id;
    }
    func_02036c9c();
    Mem_ResetAllocMode();
    return 0;
}
