#include "types.h"

typedef struct P {
    u8 pad0[0x14];
    u32 f14;
} P;

typedef struct O {
    u8 pad0[0xc];
    u8 fc[0x10];
    u32 f1c;
    u8 pad20[4];
    P *f24;
} O;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02007324(void *);
extern void func_0200ae3c(P *, u32);
extern u32 func_0200ba5c(O *);
extern void func_0200bc70(u32);

static inline BOOL has(u32 v, u32 m)
{
    switch (v & m) {
    default:
        return 1;
    case 0:
        return 0;
    }
}

void func_0200c09c(O *o, u32 v)
{
    u32 r;
    if (has(o->f1c, 0x100)) {
        P *q = o->f24;
        o->f1c &= ~0x100;
        func_0200ae3c(q, v);
        r = func_0200ba5c(o);
        if (r == 0) {
            return;
        }
        func_0200bc70(r);
        return;
    } else {
        P *p = o->f24;
        u32 s = func_02008b2c();
        p->f14 = v;
        o->f1c &= ~0x200;
        func_02007324(o->fc);
        func_02008b40(s);
    }
}
