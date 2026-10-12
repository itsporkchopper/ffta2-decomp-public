#include "types.h"
typedef struct { u8 kind; s32 val; } Out;
typedef union { s32 i; float f; } Val;
extern s32 func_02019d3c(s32, s32);
void func_01ff878c(Out *o, int mode, volatile Val a, volatile Val b) {
    if (mode != 2) {
        u8 z = 0; s32 r = a.i / b.i; o->kind = z; o->val = r;
    } else {
        o->kind = 1;
        ((Val *)&o->val)->f = a.f / b.f;
    }
}
