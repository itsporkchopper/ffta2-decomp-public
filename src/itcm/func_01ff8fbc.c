#include "types.h"
typedef struct { u8 kind; s32 val; } Out;
typedef struct { Out stack[0x40]; u8 pad[0x16]; s16 sp; } Ctx;
typedef void (*Fn)(Out *, s32, s32, s32);
extern s32 func_01ff8e70(Ctx *, s32 *, void *);
typedef struct { s32 a; s32 b; } Pair;
void func_01ff8fbc(Ctx *c, void *in0, void *in1, Fn fn) {
    volatile Pair p;
    s32 m0 = func_01ff8e70(c, (s32*)&p.a, in0);
    s32 m1 = func_01ff8e70(c, (s32*)&p.b, in1);
    if (m0 != 2 && m1 != 2) {
        fn(&c->stack[c->sp], m0, p.a, p.b);
    } else {
        if (m0 == 1) { p.a = p.a; }
        if (m1 == 1) { p.b = p.b; }
        fn(&c->stack[c->sp], 2, p.a, p.b);
    }
    c->sp++;
}
