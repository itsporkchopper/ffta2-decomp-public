#include "types.h"
typedef struct { u8 kind; s32 val; } Out;
typedef struct { Out stack[0x40]; u8 pad[0x16]; s16 sp; } Ctx;
typedef void (*Fn)(Out *, s32, s32, s32);
extern s32 func_01ff8e70(Ctx *, volatile s32 *, void *);

void func_01ff8fbc(Ctx *c, void *in0, void *in1, Fn fn) {
    volatile s32 b;
    volatile s32 a;
    s32 m0 = func_01ff8e70(c, &a, in0);
    s32 m1 = func_01ff8e70(c, &b, in1);
    if (m0 != 2 && m1 != 2) {
        fn(&c->stack[c->sp], m0, a, b);
    } else {
        if (m0 == 1) { a = a; }
        if (m1 == 1) { b = b; }
        fn(&c->stack[c->sp], 2, a, b);
    }
    c->sp++;
}
