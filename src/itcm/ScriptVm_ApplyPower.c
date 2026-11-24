#include "types.h"
typedef struct { u8 kind; s32 val; } Out;
typedef union { s32 i; float f; } Val;

extern double pow(double, double);

void ScriptVm_ApplyPower(Out *o, int mode, volatile Val a, volatile Val b) {
    if (mode != 2) {
        o->kind = 0;
        o->val = (s32)(float)pow((double)(float)a.i, (double)(float)b.i);
    } else {
        o->kind = 1;
        ((Val *)&o->val)->f = (float)pow((double)a.f, (double)b.f);
    }
}
