#include "types.h"

typedef struct {
    s8 kind;
    u8 pad[3];
    union {
        s32 value;
        struct { s16 index; s16 mode; } variable;
    } payload;
} Ins;

typedef struct {
    Ins operands[0x40];
    s16 pad0;
    s16 frameBase;
    u8 pad1[0x12];
    s16 operandDepth;
    u8 pad2[0xb0];
    s32 *globals;
    s32 **valueStack;
} Ctx;

extern void ScriptVm_PopOperand(Ins *, Ctx *);
extern s32 ScriptVm_DecodeOperand(Ctx *, s32 *, Ins *);
extern s32 _fflt(s32);
extern s32 _ffix(s32);

void ScriptVm_ApplyAssignment(s32 unused, Ins *destinationOperand, Ins *sourceOperand, Ctx *vm) {
    s32 sourceValue;
    s32 sourceKind;
    s32 *destination;
    s32 assignedValue;
    Ins *resultOperand;
    ScriptVm_PopOperand(sourceOperand, vm);
    ScriptVm_PopOperand(destinationOperand, vm);
    sourceKind = ScriptVm_DecodeOperand(vm, &sourceValue, sourceOperand);
    resultOperand = &vm->operands[vm->operandDepth++];
    switch (destinationOperand->kind) {
    case 2:
        destination = (s32 *)&vm->valueStack[vm->frameBase + destinationOperand->payload.variable.index];
        break;
    case 3:
        destination = (s32 *)&vm->globals[destinationOperand->payload.variable.index];
        break;
    case 4:
        destination = vm->valueStack[vm->frameBase + destinationOperand->payload.variable.index];
        break;
    case 5:
        destination = (s32 *)vm->globals[destinationOperand->payload.variable.index];
        break;
    }
    if (destinationOperand->payload.variable.mode != 2) {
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
    resultOperand->payload.value = *destination;
}
