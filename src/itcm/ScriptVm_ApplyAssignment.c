#include "script_vm.h"

extern s32 _fflt(s32);
extern s32 _ffix(s32);

/* unused: ScriptVm_Run passes &instruction (ScriptVm_Run.c:94) */
void ScriptVm_ApplyAssignment(u8 **unused, ScriptVmOperand *destinationOperand, ScriptVmOperand *sourceOperand, ScriptVm *vm) {
    s32 sourceValue;
    s32 sourceKind;
    s32 *destination;
    s32 assignedValue;
    ScriptVmOperand *resultOperand;
    ScriptVm_PopOperand(sourceOperand, vm);
    ScriptVm_PopOperand(destinationOperand, vm);
    sourceKind = ScriptVm_DecodeOperand(vm, &sourceValue, sourceOperand);
    resultOperand = &vm->operands[vm->operandDepth++];
    switch (destinationOperand->kind) {
    case 2:
        destination = &vm->valueStack[vm->frameBase + destinationOperand->variableIndex];
        break;
    case 3:
        destination = &vm->globals[destinationOperand->variableIndex];
        break;
    case 4:
        destination = (s32 *)vm->valueStack[vm->frameBase + destinationOperand->variableIndex];
        break;
    case 5:
        destination = (s32 *)vm->globals[destinationOperand->variableIndex];
        break;
    }
    if (destinationOperand->variableType != 2) {
        if (sourceKind != 2) {
            assignedValue = sourceValue;
        } else {
            *destination = sourceValue;
            assignedValue = _ffix(sourceValue);
        }
        *destination = assignedValue;
        resultOperand->kind = 0;
    } else {
        if (sourceKind != 1) {
            assignedValue = sourceValue;
        } else {
            assignedValue = _fflt(sourceValue);
        }
        *destination = assignedValue;
        resultOperand->kind = 1;
    }
    resultOperand->value = *destination;
}
