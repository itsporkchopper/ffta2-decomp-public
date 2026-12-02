#include "script_vm.h"

void ScriptVm_PopOperand(ScriptVmOperand *operand, ScriptVm *vm) {
    vm->operandDepth--;
    *operand = vm->operands[vm->operandDepth];
}
