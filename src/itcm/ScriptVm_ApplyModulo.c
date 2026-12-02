#include "script_vm.h"

extern double fmod(double, double);

void ScriptVm_ApplyModulo(ScriptVmOperand *resultOperand, int mode, ScriptVmValue a, ScriptVmValue b) {
    if (mode != 2) {
        resultOperand->kind = 0;
        resultOperand->value = a.i % b.i;
    } else {
        resultOperand->kind = 1;
        resultOperand->floatValue = (float)fmod((double)a.f, (double)b.f);
    }
}
