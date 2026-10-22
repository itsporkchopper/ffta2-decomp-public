#include "types.h"

typedef struct Dst { u16 a; u16 b; u8 c; u8 d; } Dst;
typedef struct Ent { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } Ent;

extern Ent *func_020b1888(u8 *p, u32 n);
extern u32 func_020a51d4(u8 *a, u32 b);
extern void func_020b0dd4(Ent *e, u32 a, u8 *b, u32 c);
extern void func_020b0b7c(Ent *e, u32 a);
extern void func_020b020c(Ent *e, u32 a, u32 b);

BOOL func_ov007_0213f478(u8 *p, u8 *base, u32 unused, s32 idx)
{
    Dst *q;
    Ent *e;
    u32 on;

    if (*(u16 *)(p + 0x84) == 0xffff) {
        return 0;
    }
    q = (Dst *)(p + 0x88) + idx;
    switch (q->c) {
    case 0:
        on = 0;
        break;
    case 1:
        on = 1;
        break;
    }
    e = func_020b1888(base, 3);
    e->f = on;
    if (on) {
        u8 *o = *(u8 **)(p + 0xac);
        s32 k;
        u8 *d;
        u32 t;
        if (o == 0) {
            k = 0;
        } else {
            k = *(s16 *)(o + 0xa8) + *(s16 *)(o + 0xa2) + *(s16 *)(o + 0x9e) * *(s16 *)(o + 0xa6);
        }
        d = *(u8 **)(p + 0xa8) + (idx - k) * 0x80;
        t = (u8)func_020a51d4(d, q->b);
        func_020b0dd4(e, 0, d, 0x80);
        func_020b0b7c(e, t);
    }
    func_020b020c(func_020b1888(base, 4), q->a, 0);
    return 1;
}
