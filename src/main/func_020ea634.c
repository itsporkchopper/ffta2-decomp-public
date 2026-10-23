#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
    u32 fc;
    s32 f10;
    u8 pad14[4];
    s32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    s32 f28;
    u8 b2c;
    u8 pad2d;
    u16 h2e;
    u8 pad30[4];
    u16 h34;
    u16 h36;
} E;

typedef struct {
    u32 f0;
} T;

typedef struct {
    u8 pad[0xc];
    T *fc;
} A;

typedef struct {
    u8 pad[0x14];
    void *f14;
    u32 pad18;
    E *f1c;
} B;

extern E *func_020ea5ec(T *t);
extern u32 func_020415d8(u32 a, E *e);
extern void func_020a18a4(s32 a, void *b);
extern void func_02009594(void *p, s32 v, u32 n);
extern u16 func_0204aa60(u32 a);
extern u32 func_020a1768(s32 a, s32 b);
extern void func_0204d4f8(u32 a, u32 b, u32 c, s32 d);
extern void func_020ea514(void);

void func_020ea634(A *a, B *b, u32 c, u32 d, u32 e, u16 f)
{
    E *p;
    p = b->f1c;
    if (p == 0) {
        b->f1c = func_020ea5ec(a->fc);
        a->fc->f0 = func_020415d8(a->fc->f0, b->f1c);
        b->f1c->f8 = b->f1c->f8 + 1;
    } else {
        if (p->f10 != -1) {
            func_020a18a4(1, &p->f10);
        }
    }
    p = b->f1c;
    func_02009594(&p->f10, 0, 0x24);
    p->f18 = -100;
    p->f28 = 0x1000;
    p->b2c = 0x1f;
    p->f20 = 0;
    p->h2e = 0x7fff;
    b->f1c->f1c = c;
    b->f1c->f24 = d;
    {
        u16 r = func_0204aa60(b->f1c->f1c);
        b->f1c->h34 = r;
    }
    b->f1c->h36 = f;
    {
        u32 h = func_020a1768(1, b->f1c->h34 << 6);
        b->f1c->f10 = h;
    }
    b->f1c->f20 = e;
    func_0204d4f8(b->f1c->f10, b->f1c->f1c, b->f1c->f24, 0);
    b->f14 = func_020ea514;
    b->f1c->f28 = 0x1000;
}
