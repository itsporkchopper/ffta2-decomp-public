#include "script_vm.h"
void ScriptVm_ApplyBinaryOp(ScriptVm *vm, ScriptVmOperand *in0, ScriptVmOperand *in1, ScriptVmBinaryOpFn operation) {
    ScriptVmValue v1;
    ScriptVmValue v0;
    s32 m0 = ScriptVm_DecodeOperand(vm, (s32 *)&v0, in0);
    s32 m1 = ScriptVm_DecodeOperand(vm, (s32 *)&v1, in1);
    if (m0 != 2 && m1 != 2) {
        operation(&vm->operands[vm->operandDepth], m0, v0, v1);
    } else {
        if (m0 == 1) { v0.f = v0.f; }
        if (m1 == 1) { v1.f = v1.f; }
        operation(&vm->operands[vm->operandDepth], 2, v0, v1);
    }
    vm->operandDepth++;
}
