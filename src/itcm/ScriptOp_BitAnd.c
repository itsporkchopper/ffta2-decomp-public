#include "script_vm.h"
void ScriptOp_BitAnd(ScriptVmOperand *o, int mode, volatile ScriptVmValue a, volatile ScriptVmValue b) {
    if (mode != 2) {
        o->kind = 0;
        o->value = a.i & b.i;
    } else {
        o->kind = 1;
        o->value = (s32)a.f & (s32)b.f;
    }
}
