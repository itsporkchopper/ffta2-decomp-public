#include "script_vm.h"

extern double pow(double, double);

void ScriptVm_ApplyPower(ScriptVmOperand *resultOperand, int mode, volatile ScriptVmValue a, volatile ScriptVmValue b) {
    if (mode != 2) {
        resultOperand->kind = 0;
        resultOperand->value = (s32)(float)pow((double)(float)a.i, (double)(float)b.i);
    } else {
        resultOperand->kind = 1;
        resultOperand->floatValue = (float)pow((double)a.f, (double)b.f);
    }
}
