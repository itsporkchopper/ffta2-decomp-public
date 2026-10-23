#include "types.h"
typedef struct { u8 pad[8]; u32 f8; u8 b0c; u8 st; u8 pad2[2]; u32 f10; u16 h14; u8 b16; u8 b17; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern struct { u32 f0, f4, f8; R *fc; u32 f10, f14; } data_0212eff8;
extern R *func_02099128(s32 a, void *b, s32 c, s32 d);
extern void func_0209c0ec(void);
extern u32 func_020b4e18(u32 o, u32 m);
extern s32 func_020b6140(u32 o, u32 k);
extern s32 func_0206deac(u32 o);
extern u32 func_020a48b0(u32 o);
extern void func_02099e50(u32 a, u32 b);
static inline BOOL zero6(u32 o) {
    return func_020b4e18(o, 6) == 0;
}
static inline BOOL nz4(u32 o) {
    return func_020b4e18(o, 4) != 0;
}
#pragma opt_lifetimes off
void func_0209bed8(u32 arg, u32 unused, s32 flag)
{
    R *r;
    O *o;
    u32 f;
    u32 q;
    u16 a;
    u32 t;
    if (data_0212eff8.fc != 0) return;
    r = func_02099128(0x18, func_0209c0ec, 0x84, 0);
    data_0212eff8.fc = r;
    o = r->o;
    o->st = 0;
    o->f8 = arg;
    o->f10 = 0x33;
    o->b17 = 1;
    o->b16 = 1;
    if (!zero6(arg)) {
        switch (func_0206deac(arg)) {
        case 0: o->b16 = 1; break;
        case 2: o->b16 = 0; break;
        case 3: o->b16 = 2; break;
        case 1: o->b16 = 3; break;
        default: o->b16 = 1; break;
        }
    }
    if (o->b17 != 0) {
        if (func_020b6140(arg, 0x4f) == 0) o->b17 = 0;
    }
    if (o->b17 != 0) {
        f = (o->b16 & 1) != 0;
        q = func_020a48b0(arg);
        func_02099e50(q, f);
    }
    a = func_020b6140(arg, 0xb5);
    if (!nz4(arg)) {
        a = a / 3;
        a = a * 2;
        if (flag == 0) a = a + 1;
        t = a + 0x39;
    } else {
        a = a - 0x16;
        a = a * 2;
        if (flag == 0) a = a + 1;
        t = a + 0x47;
    }
    a = t + 0xc700; o->h14 = a; o->h14 = a; o->h14 = a;
}
