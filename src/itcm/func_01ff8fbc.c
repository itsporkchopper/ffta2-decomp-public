#include "types.h"
typedef struct { u8 kind; s32 val; } Out;
typedef struct { Out stack[0x40]; u8 pad[0x16]; s16 sp; } Ctx;
typedef void (*Fn)(Out *, s32, s32, s32);
extern s32 func_01ff8e70(Ctx *, volatile s32 *, void *);

void func_01ff8fbc(Ctx *c, void *in0, void *in1, Fn fn) {
    volatile s32 v[2];
    volatile s32 *p0;
    volatile s32 *p1;
    s32 m0 = func_01ff8e70(c, &v[0], in0);
    s32 m1 = func_01ff8e70(c, &v[1], in1);
    if (m0 != 2 && m1 != 2) {
        p0 = &v[0];
        p1 = &v[1];
        fn(&c->stack[c->sp], m0, *p0, *p1);
    } else {
        if (m0 == 1) { v[0] = v[0]; }
        if (m1 == 1) { v[1] = v[1]; }
        p0 = &v[0];
        p1 = &v[1];
        fn(&c->stack[c->sp], 2, *p0, *p1);
    }
    c->sp++;
}
