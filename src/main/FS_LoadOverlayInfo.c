#include "types.h"
#pragma opt_propagation off

typedef struct { void *a; u32 b; } S;

typedef struct F {
    u8 pad0[0x20];
    u32 f20, f24, f28;
} F;

typedef struct B {
    u8 pad0[0x24];
    u32 f24, f28;
    u8 pad2c[0x1c];
} B;

typedef struct G {
    u8 *f0;
    u32 f4;
} G;

extern G data_02120964;
extern G data_0212096c;
extern u8 data_02120974[];
extern void func_02009650(u8 *, F *, u32);
extern void func_0200c148(B *);
extern void func_0200c470(B *);
extern S func_0200c878(F *);
extern BOOL func_0200c3b8(B *, S);
extern BOOL func_0200c8a0(F *, u32, u32, u8 *, u32, u32, u32, u32);

BOOL FS_LoadOverlayInfo(F *f, u32 flag, u32 n)
{
    B b;
    S s;
    G *g;
    u8 *base;
    u32 off;

    if (flag == 0) {
        g = &data_02120964;
    } else {
        g = &data_0212096c;
    }
    base = g->f0;
    if (base != 0) {
        off = n << 5;
        if (off >= g->f4) {
            return 0;
        }
        func_02009650(base + off, f, 0x20);
        f->f20 = flag;
        func_0200c148(&b);
        s = func_0200c878(f);
        if (!func_0200c3b8(&b, s)) {
            return 0;
        }
        f->f24 = b.f24;
        f->f28 = b.f28 - b.f24;
        func_0200c470(&b);
        return 1;
    } else {
        u32 *p = (u32 *)0x027ffe50;
        return func_0200c8a0(f, flag, n, data_02120974, p[0], p[1], p[2], p[3]);
    }
}
