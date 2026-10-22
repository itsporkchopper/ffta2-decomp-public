#include "types.h"

typedef struct { s32 v[4]; } V;
typedef struct { s32 m[16]; } Mt;
typedef struct { u8 pad[0x9e]; u8 a2; u8 a3; u8 a0; u8 a1; } P;
typedef struct {
    Mt m0;
    Mt m1;
    V v80;
    u8 pad90[0x20];
    s32 b0;
    s32 b4;
    s32 b8;
    u8 padbc[4];
    V vc0;
    u8 padd0[0x10];
    P *p;
} S;

extern void func_ov000_01ffe028(void *a, void *b, s32 c);
extern void func_ov000_01ffe94c(void *a, void *b);
extern void func_ov000_01ffe980(void *a, void *b);
extern void func_ov000_01ffe7a4(void *a, void *b, void *c);
extern void func_ov000_01ffe528(void *a, void *b, void *c);
extern void func_ov000_01ffd224(void *a);
extern void func_ov000_01ffd29c(void *a, void *b);
extern void func_020021a8(void *a, void *b, void *c);
extern void func_02002018(void *a, void *b, s32 c, s32 d, s32 e);
extern void func_02028b74(void *self, void *v);
extern void func_02028bbc(void *self, void *v);
extern void func_02028ae4(void *self, void *v);
extern void func_02028b2c(void *self, void *v);

void func_02028874(S *self, void *arg)
{
    V v;
    Mt m;
    func_ov000_01ffe028((u8 *)self + 0x90, self, self->p->a0);
    if (self->p->a1 == 0) func_ov000_01ffe94c(&self->v80, arg);
    switch (self->p->a3) {
    case 2:
        func_02028b74(self, &m);
        m.m[12] = 0;
        m.m[13] = 0;
        m.m[14] = 0;
        m.m[15] = 0x1000;
        func_020021a8(&m, self, self);
        break;
    case 3:
        func_02028bbc(self, &m);
        m.m[12] = 0;
        m.m[13] = 0;
        m.m[14] = 0;
        m.m[15] = 0x1000;
        func_020021a8(&m, self, self);
        break;
    case 1:
        v = self->vc0;
    again:
        if (self->p->a1 != 0) func_ov000_01ffe980(&v, arg);
        else func_ov000_01ffe980(&v, &self->v80);
        switch (self->p->a0) {
        case 3:
        case 5:
            func_ov000_01ffe7a4(&m, &v, (u8 *)self + 0xd0);
            break;
        case 1:
        case 4:
            v.v[0] = -v.v[0];
            v.v[1] = -v.v[1];
            v.v[2] = -v.v[2];
            func_ov000_01ffe7a4(&m, &v, (u8 *)self + 0xd0);
            break;
        case 0:
        case 2:
            func_ov000_01ffe528(&m, &v, (u8 *)self + 0xd0);
            break;
        }
        func_020021a8(self, &m, self);
        break;
    case 4:
        func_02028ae4(self, &v);
        goto again;
    case 5:
        func_02028b2c(self, &v);
        goto again;
    }
    if (self->p->a1 != 0) {
        func_ov000_01ffd224(self);
        func_ov000_01ffd29c(&self->v80, &self->v80);
        func_ov000_01ffe94c(&self->v80, arg);
    }
    self->m1 = self->m0;
    func_02002018(self, self, self->b0, self->b4, self->b8);
    ((s32 *)self)[0x23] = 0x1000;
    *(V *)((u8 *)self + 0x30) = self->v80;
    *(V *)((u8 *)self + 0x70) = self->v80;
}
