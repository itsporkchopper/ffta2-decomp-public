#include "types.h"
typedef struct { u8 kind; s32 val; } Out;
typedef union { s32 i; float f; } Val;
void ScriptOp_BitAnd(Out *o, int mode, volatile Val a, volatile Val b) {
    if (mode != 2) {
        o->kind = 0;
        o->val = a.i & b.i;
    } else {
        o->kind = 1;
        o->val = (s32)a.f & (s32)b.f;
    }
}
