#include "types.h"
typedef struct { u8 kind; s32 val; } Out;
typedef struct { Out stack[0x40]; u8 pad[0x16]; s16 sp; } Ctx;
typedef union { s32 i; float f; } Val;

extern void ScriptVm_PopOperand(Out *, Ctx *);
extern s32 ScriptVm_DecodeOperand(Ctx *, Val *, Out *);

void ScriptVm_ApplyLogicalNot(s32 unused, Out *in, Ctx *c) {
    Val v;
    s32 m;
    Out *o;
    ScriptVm_PopOperand(in, c);
    m = ScriptVm_DecodeOperand(c, &v, in);
    o = &c->stack[c->sp++];
    o->kind = 0;
    if (m == 1) {
        o->val = v.i == 0;
    } else {
        o->val = !v.f;
    }
}
