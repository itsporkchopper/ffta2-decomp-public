#include "types.h"

typedef struct O {
    u32 f0;
    struct O *parent;
    struct O *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x78 - 0x1a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 pad8 : 2;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} O;

typedef struct { u32 a, b, c; } V3;
extern const V3 data_0211a9a4;
extern void func_020b2800(O *o, void *v);
extern void func_020b1f68(O *o);
extern void func_020b274c(O *o, s32 v);

void func_020b1fdc(O *o)
{
    V3 v;

    if (o == 0) {
        return;
    }
    v = data_0211a9a4;
    func_020b2800(o, &v);
    if (o->b0 == 0) {
        func_020b1f68(o);
        return;
    }
    func_020b274c(o, 0);
    o->b6 = 1;
}
