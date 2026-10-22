#include "types.h"

typedef struct { u8 pad[0x87]; u8 f87; u8 f88; u8 pad2[3]; s32 f8c; s32 f90; s32 f94; s32 b0 : 1; u32 f9c; u32 fa0; } O;
typedef struct { s32 k; s32 v; u32 p; } M;

extern u32 func_0201ead8(void);
extern u32 func_0201eae8(void);
extern u32 func_0201eac8(void);
extern u32 func_020ca450(void);
extern s32 func_020b2800(u32, M *);
extern void func_020b472c(u32, u32, u32, u32, u32);

void func_ov012_02134760(O *o) {
    u32 a = func_0201ead8();
    u32 b = func_0201eae8();
    M m;
    u32 p;
    u32 r1, r2, r3;
    if (o->b0 != 0) return;
    if (o->f94 == -1) return;
    if (o->f90 == 0) {
        if (a & 0x20) {
            m.k = 0x14;
            m.v = 0x20000;
            m.p = o->f8c | (o->f90 << 16);
            if (func_020b2800(o->fa0, &m) != 0) return;
        }
    } else if (o->f90 == o->f88 - 1) {
        if (b & 0x10) {
            m.k = 0x14;
            m.v = 0x30000;
            m.p = o->f8c | (o->f90 << 16);
            if (func_020b2800(o->fa0, &m) != 0) return;
        }
    }
    if (o->f8c == 0) {
        if (b & 0x40) {
            m.k = 0x14;
            m.v = 0;
            m.p = o->f8c | (o->f90 << 16);
            if (func_020b2800(o->fa0, &m) != 0) return;
        }
    } else if (o->f8c == o->f87 - 1) {
        if (b & 0x80) {
            m.k = 0x14;
            m.v = 0x10000;
            m.p = o->f8c | (o->f90 << 16);
            if (func_020b2800(o->fa0, &m) != 0) return;
        }
    }
    p = o->f9c;
    r1 = func_0201ead8();
    r2 = func_0201eae8();
    r3 = func_0201eac8();
    func_020b472c(p, r1, r2, r3, func_020ca450());
}
