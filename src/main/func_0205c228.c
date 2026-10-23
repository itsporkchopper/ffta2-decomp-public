#include "types.h"

typedef struct T {
    u8 pad[0x10];
    u8 f10;
    u8 f11;
    u16 f12;
    void *f14;
    void *f18;
} T;

typedef struct A {
    void *f0;
    void *f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
} A;

extern T *func_02064358(void *, void *);
extern u8 func_02064d9c(void *);
extern A *func_020427d8(u32);
extern void func_02009594(void *, s32, s32);
extern void func_0205bedc(void);
extern void func_0205c0bc(void);

void func_0205c228(void *a, void *b, s32 c, s32 d)
{
    A *p;
    T *t = func_02064358(a, b);
    t->f10 = 6;
    t->f12 = 1;
    t->f11 = func_02064d9c(b);
    t->f14 = c ? (void *)func_0205bedc : (void *)func_0205c0bc;
    p = t->f18 = func_020427d8(0x20);
    func_02009594(p, 0, 0x20);
    p->f4 = b;
    p->f0 = a;
    p->f10 = 0;
    p->f14 = c;
    p->fc = 0;
    p->f8 = d;
    t = func_02064358(a, b);
    t->f10 = 7;
    t->f12 = 1;
}
