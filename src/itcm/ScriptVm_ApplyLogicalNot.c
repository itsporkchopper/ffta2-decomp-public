#include "script_vm.h"

/* unused: ScriptVm_Run passes &instruction (ScriptVm_Run.c:87) */
void ScriptVm_ApplyLogicalNot(u8 **unused, ScriptVmOperand *operand, ScriptVm *vm) {
    ScriptVmValue value;
    s32 operandKind;
    ScriptVmOperand *resultOperand;
    ScriptVm_PopOperand(operand, vm);
    operandKind = ScriptVm_DecodeOperand(vm, (s32 *)&value, operand);
    resultOperand = &vm->operands[vm->operandDepth++];
    resultOperand->kind = 0;
    if (operandKind == 1) {
        resultOperand->value = value.i == 0;
    } else {
        resultOperand->value = !value.f;
    }
}
