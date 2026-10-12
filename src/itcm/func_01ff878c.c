#include "types.h"
typedef struct { u8 kind; s32 val; } Out;
typedef union { s32 i; float f; } Val;
extern float _fdiv(float, float);

void func_01ff878c(Out *o, int mode, volatile Val a, volatile Val b) {
    if (mode != 2) {
        o->kind = 0;
        o->val = a.i / b.i;
    } else {
        o->kind = 1;
        ((Val *)&o->val)->f = _fdiv(a.f, b.f);
    }
}
