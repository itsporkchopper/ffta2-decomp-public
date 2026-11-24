#include "types.h"
typedef struct { u8 kind; s32 val; } Out;
typedef union { s32 i; float f; } Val;

extern double func_02017014(double, double);

void ScriptVm_ApplyModulo(Out *o, int mode, Val a, Val b) {
    if (mode != 2) {
        o->kind = 0;
        o->val = a.i % b.i;
    } else {
        o->kind = 1;
        ((Val *)&o->val)->f = (float)func_02017014((double)a.f, (double)b.f);
    }
}
