#include "types.h"
typedef struct { u8 kind; s32 val; } Out;
typedef struct { Out stack[0x40]; u8 pad[0x16]; s16 sp; } Ctx;
typedef union { s32 i; float f; } Val;
typedef void (*Fn)(Out *, s32, Val, Val);
extern s32 ScriptVm_DecodeOperand(Ctx *, Val *, void *);
void ScriptVm_ApplyBinaryOp(Ctx *c, void *in0, void *in1, Fn fn) {
    Val v1;
    Val v0;
    s32 m0 = ScriptVm_DecodeOperand(c, &v0, in0);
    s32 m1 = ScriptVm_DecodeOperand(c, &v1, in1);
    if (m0 != 2 && m1 != 2) {
        fn(&c->stack[c->sp], m0, v0, v1);
    } else {
        if (m0 == 1) { v0.f = v0.f; }
        if (m1 == 1) { v1.f = v1.f; }
        fn(&c->stack[c->sp], 2, v0, v1);
    }
    c->sp++;
}
