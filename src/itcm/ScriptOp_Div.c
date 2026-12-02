#include "script_vm.h"
extern float _fdiv(float, float);

void ScriptOp_Div(ScriptVmOperand *o, int mode, ScriptVmValue a, ScriptVmValue b) {
    if (mode != 2) {
        o->kind = 0;
        o->value = a.i / b.i;
    } else {
        o->kind = 1;
        o->floatValue = _fdiv(a.f, b.f);
    }
}
