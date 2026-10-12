#include "types.h"
typedef struct { u8 kind; s32 val; } Out;
typedef struct { Out stack[0x40]; u8 pad[0x16]; s16 sp; } Ctx;
typedef union { s32 i; float f; } Val;

extern void func_01ff864c(Out *, Ctx *);
extern s32 func_01ff8e70(Ctx *, Val *, Out *);

void func_01ff907c(s32 unused, Out *in, Ctx *c) {
    Val v;
    s32 m;
    Out *o;
    func_01ff864c(in, c);
    m = func_01ff8e70(c, &v, in);
    o = &c->stack[c->sp++];
    o->kind = 0;
    if (m == 1) {
        o->val = v.i == 0;
    } else {
        o->val = !v.f;
    }
}
