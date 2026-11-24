#include "types.h"
typedef struct { u8 pad[0x34]; u32 f34; } P;
typedef struct { u32 a; u16 idx; u16 b; u32 c; } T;
typedef struct { P *p; u32 pos; } X;
typedef struct { u32 w0; u16 h4; u16 h6; } B;
typedef struct { u8 pad0[8]; P *p; u8 pad10[0x14]; T t20; u32 pad2c; T t30; } F;
extern s32 FSi_ReadTable(X *, void *, u32);
s32 func_0200b1c4(F *f) {
    B b;
    X x;
    P *p = f->p;
    T *t = &f->t30;
    s32 r;
    x.p = p;
    x.pos = p->f34 + t->idx * 8;
    r = FSi_ReadTable(&x, &b, 8);
    if (r == 0) {
        f->t20 = *t;
        if (t->b == 0 && t->c == 0) {
            *(u16 *)((u8 *)f + 0x26) = b.h4;
            *(u32 *)((u8 *)f + 0x28) = p->f34 + b.w0;
        }
        *(u32 *)((u8 *)f + 0x2c) = b.h6 & 0xfff;
    }
    return r;
}
