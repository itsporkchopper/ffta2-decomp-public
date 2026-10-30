#include "types.h"
#pragma opt_propagation off


typedef struct R { s16 x, y; u16 w, h; } R;
typedef struct C {
    u8 pad0[0x32];
    s16 f32;
    s32 f34;
    s32 f38;
    u8 pad3c[4];
} C;

typedef s32 (*Cb)(void *a, void *b, void *c, s32 d);

typedef struct O {
    u16 f1c;
    u16 f1e;
    u16 f20;
    u16 f22;
} O_;

typedef struct S {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad20[4];
    u8 pad24[0x12];
    u8 f36;
    u8 pad37[5];
    u32 f3c;
    s32 f40_ : 4;
    s32 f44 : 8;
} S;

typedef struct T {
    u8 pad0[0x1c];
    u16 f1c;
    u16 f1e;
    u16 f20;
    u16 f22;
    u8 pad24[0x60];
    void *f84;
    u8 pad88[0x0c];
    s16 f94;
    s16 f96;
    u8 pad98[4];
    s16 f9c;
    s16 f9e;
    s16 fa0;
    u8 pada2[0x0e];
    s32 fb0;
    u8 padb4[0x14];
    Cb fc8;
} T;

extern s32 func_020a4d00(R *a, R *b);
extern void func_020b1708(void *p);
extern void func_020b13b4(void *a, void *b, s32 x, s32 y, s32 z);

#define HW_PUSH ((vu32 *)0x4000444)

void func_020b3208(S *self, T *o, C *p)
{
    C c;
    s32 row;
    s32 col;
    s32 px;
    s32 t14;
    u8 *cnt;
    s32 maxB;
    s32 maxA;
    Cb cb;
    R a;
    s32 idx;
    R b;
    cb = o->fc8;
    if (cb == 0 || o->fa0 == 0) {
        return;
    }
    { u16 x = o->f1c; u16 y = o->f1e;
      a.x = x; a.y = y;
      { u16 w = o->f20; u16 h = o->f22;
        a.w = w; a.h = h; }
    }
    b.x = self->f1c + a.x;
    b.y = self->f1e + a.y;
    b.w = o->f94;
    b.h = o->f96;
    c = *p;
    idx = 0;
    self->f36 = 0;
    self->f3c = 0xffff;
    cnt = &self->f36;
    maxA = p->f34;
    maxB = p->f38;
    row = 0;
    goto rowcond;
rowbody:
    b.x = self->f1c + a.x;
    col = 0;
    goto colcond;
colbody:
    if (idx >= o->fa0) goto next;
    t14 = o->f96 * row;
    px = o->f94 * col;
    if (func_020a4d00(&a, &b) == 0) goto step;
    func_020b1708((u8 *)self + 0x24);
    if (cb(o->f84, (u8 *)self + 0x24, &c, idx) == 0) {
        (*cnt)++;
        goto next;
    }
    c.f32 = self->f44;
    c.f34 = p->f34;
    c.f38 = p->f38;
    HW_PUSH[0] = 0;
    HW_PUSH[0xb] = px;
    HW_PUSH[0xb] = t14;
    HW_PUSH[0xb] = 0;
    func_020b13b4((u8 *)self + 0x24, &c, (s16)px, (s16)t14, 0x1000);
    HW_PUSH[1] = 1;
    if (maxB < c.f38) {
        maxB = c.f38;
    }
    if (maxA > c.f34) {
        maxA = c.f34;
    }
    (*cnt)++;
    if (self->f3c != 0xffff) {
        o->fb0 = self->f3c;
    }
step:
    b.x = b.x + o->f94;
next:
    cnt = &self->f36;
    col++;
    idx++;
colcond:
    if (col < o->f9e) goto colbody;
    row++;
    b.y = b.y + o->f96;
rowcond:
    if (row < o->f9c) goto rowbody;
    p->f34 = maxA;
    p->f38 = maxB;
    if (self->f3c == 0xffff) {
        o->fb0 = maxA;
    }
}
