#include "script_vm.h"

s32 ScriptVm_DecodeOperand(ScriptVm *vm, s32 *out, ScriptVmOperand *operand) {
    switch (operand->kind) {
    case 0:
        *out = operand->value;
        return 1;
    case 1:
        *out = operand->value;
        return 2;
    case 2:
        *out = vm->valueStack[vm->frameBase + operand->variableIndex];
        return operand->variableType;
    case 3:
        *out = vm->globals[operand->variableIndex];
        return operand->variableType;
    case 4:
        *out = *(s32 *)vm->valueStack[vm->frameBase + operand->variableIndex];
        switch (operand->variableType) {
        case 3:
            return 1;
        case 4:
            return 2;
        }
        return operand->variableType;
    case 5:
        *out = *(s32 *)vm->globals[operand->variableIndex];
        switch (operand->variableType) {
        case 3:
            return 1;
        case 4:
            return 2;
        }
        return operand->variableType;
    case 0x36:
        *out = operand->value;
        return 3;
    case 0x37:
        *out = operand->value;
        return 4;
    default:
        return 0;
    }
}
