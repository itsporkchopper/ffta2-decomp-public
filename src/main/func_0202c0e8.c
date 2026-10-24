#include "types.h"

extern void *func_020290b4(void *h, u32 id);
extern void func_02028ae4(void *a, void *out);
extern void func_02028b2c(void *a, void *out);
extern void func_ov000_01ffe94c(void *a, void *b);
extern void func_ov000_01ffd224(void *a);
extern void func_ov000_01ffd29c(void *a, void *b);

typedef struct { u8 pad0[0x223]; u8 f223; u8 pad1[2]; u16 f226; } Q;

typedef struct {
    u8 pad0[0x10]; void *h10;
    u8 pad1[0x58]; u8 f6c[0x80];
    Q *q;
} O;

void func_0202c0e8(O *o)
{
    u8 buf[16];
    Q *q = o->q;
    void *r;
    if (q->f226 == 0) return;
    switch (q->f223) {
    case 3:
        r = func_020290b4(o->h10, q->f226);
        if (r == 0) return;
        func_02028ae4(r, buf);
        func_ov000_01ffe94c(o->f6c, buf);
        break;
    case 4:
        r = func_020290b4(o->h10, q->f226);
        if (r == 0) return;
        func_02028b2c(r, buf);
        func_ov000_01ffe94c(o->f6c, buf);
        break;
    case 5:
        r = func_020290b4(o->h10, q->f226);
        if (r == 0) return;
        func_ov000_01ffe94c(o->f6c, (u8 *)r + 0x30);
        break;
    case 8:
        r = func_020290b4(o->h10, q->f226);
        if (r == 0) return;
        func_ov000_01ffd224(r);
        func_ov000_01ffd29c(o->f6c, o->f6c);
        break;
    case 11:
        r = func_020290b4(o->h10, q->f226);
        if (r == 0) return;
        func_ov000_01ffd224(r);
        func_ov000_01ffd29c(o->f6c, o->f6c);
        break;
    }
}
