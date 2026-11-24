#include "types.h"
typedef struct { u8 kind; u8 p1, p2, p3; u32 value; } E;
typedef struct { u32 a, b; } W;
typedef struct {
    E operands[64];
    s16 valueStackTop, frameBase;
    s32 loopCounter, intResult, floatResultBits;
    s32 instructionOffset;
    s16 savedStackTop, operandDepth;
    u8 pad218[4];
    s32 (*nativeCallback)(void *, u32);
    u8 pad220[0xa4];
    u8 *program;
    s32 *globals;
    s32 *valueStack;
} S;
typedef struct { s8 opcode; u8 byteLength; s16 h2; s16 h4; s16 h6; } I;
extern void ScriptOp_Add(void);
extern void ScriptOp_Sub(void);
extern void ScriptOp_Mul(void);
extern void ScriptOp_Div(void);
extern void ScriptOp_BitOr(void);
extern void ScriptOp_BitAnd(void);
extern void ScriptOp_BitXor(void);
extern void ScriptOp_Shl(void);
extern void ScriptOp_Shr(void);
extern void ScriptVm_ApplyPower(void);
extern void ScriptVm_ApplyModulo(void);
extern void ScriptOp_Eq(void);
extern void ScriptOp_Ge(void);
extern void ScriptOp_Gt(void);
extern void ScriptOp_Le(void);
extern void ScriptOp_Lt(void);
extern void ScriptOp_Ne(void);
extern void ScriptOp_LogicalAnd(void);
extern void ScriptOp_LogicalOr(void);
extern void ScriptVm_PopOperand(void *, S *);
extern void ScriptVm_ApplyBinaryOp(S *, void *, void *, void *);
extern void ScriptVm_ApplyLogicalNot(u8 **, void *, S *);
extern void ScriptVm_ApplyAssignment(u8 **, void *, void *, S *);
extern s32 ScriptVm_DecodeOperand(S *, s32 *, void *);
extern s32 _ffix(s32);
extern s32 _fflt(s32);
extern void MI_CpuCopy8(void *, void *, u32);

#define BIN(f) \
    ScriptVm_PopOperand(&operandA, vm); \
    ScriptVm_PopOperand(&operandB, vm); \
    ScriptVm_ApplyBinaryOp(vm, &operandB, &operandA, (void *)f); \
    break;

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
s32 ScriptVm_Run(S *vm) {
    u8 *instruction;
    s32 decodedValue;
    W operandB;
    W operandA;
    volatile u16 nativeFunctionId;
    s32 r;
    E *resultOperand;
    u8 *program;
    s32 instructionOffset;

top:
    program = vm->program;
    instructionOffset = vm->instructionOffset;
    instruction = program + instructionOffset;
    switch (*(s8 *)instruction) {
    case -1:
        break;
    case 0: case 1: case 2: case 3: case 4: case 5:
        vm->operands[vm->operandDepth++] = *(E *)instruction;
        break;
    case 6:
        BIN(ScriptOp_Add)
    case 7:
        BIN(ScriptOp_Sub)
    case 8:
        BIN(ScriptOp_Mul)
    case 9:
        BIN(ScriptOp_Div)
    case 10:
        BIN(ScriptOp_BitOr)
    case 11:
        BIN(ScriptOp_BitAnd)
    case 12:
        BIN(ScriptOp_BitXor)
    case 13:
        BIN(ScriptOp_Shl)
    case 14:
        BIN(ScriptOp_Shr)
    case 15:
        BIN(ScriptVm_ApplyPower)
    case 16:
        BIN(ScriptVm_ApplyModulo)
    case 17:
        BIN(ScriptOp_Eq)
    case 18:
        BIN(ScriptOp_Ge)
    case 19:
        BIN(ScriptOp_Gt)
    case 20:
        BIN(ScriptOp_Le)
    case 21:
        BIN(ScriptOp_Lt)
    case 22:
        BIN(ScriptOp_Ne)
    case 23:
        ScriptVm_ApplyLogicalNot(&instruction, &operandB, vm);
        break;
    case 24:
        BIN(ScriptOp_LogicalAnd)
    case 25:
        BIN(ScriptOp_LogicalOr)
    case 26:
        ScriptVm_ApplyAssignment(&instruction, &operandB, &operandA, vm);
        break;
    case 27:
        vm->operandDepth = 0;
        break;
    case 28:
        vm->valueStackTop += ((I *)instruction)->h2;
        break;
    case 29:
        vm->frameBase = vm->valueStackTop;
        break;
    case 30:
        vm->valueStackTop = vm->frameBase;
        break;
    case 31:
        ScriptVm_PopOperand(&operandB, vm);
        ScriptVm_DecodeOperand(vm, &decodedValue, &operandB);
        vm->operandDepth = 0;
        if (decodedValue != 0) break;
        vm->instructionOffset += ((I *)instruction)->h2;
        goto top;
    case 32:
        ScriptVm_PopOperand(&operandB, vm);
        ScriptVm_DecodeOperand(vm, &decodedValue, &operandB);
        vm->operandDepth = 0;
        if (decodedValue == 0) break;
        vm->instructionOffset += ((I *)instruction)->h2;
        goto top;
    case 33:
        vm->operandDepth = 0;
        vm->instructionOffset += ((I *)instruction)->h2;
        goto top;
    case 34: {
        ScriptVm_PopOperand(&operandB, vm);
        ScriptVm_DecodeOperand(vm, &decodedValue, &operandB);
        {
            s32 switchValue = decodedValue;
            u8 *switchInstruction = instruction;
            s32 j = 0;
            for (;;) {
                if (j >= ((volatile I *)switchInstruction)->h2) break;
                if (switchValue == *(s32 *)(switchInstruction + 4 + j * 8)) {
                    vm->instructionOffset += *(s32 *)(switchInstruction + 8 + j * 8);
                    goto top;
                }
                j++;
            }
        }
        break;
    }
    case 35:
        ScriptVm_PopOperand(&operandB, vm);
        r = ScriptVm_DecodeOperand(vm, &decodedValue, &operandB);
        if (r == 1) {
            vm->loopCounter = decodedValue;
        } else {
            vm->loopCounter = _ffix(decodedValue);
        }
        break;
    case 36:
        vm->loopCounter--;
        vm->operandDepth = 0;
        if (vm->loopCounter == 0) break;
        vm->instructionOffset += ((I *)instruction)->h2;
        goto top;
    case 37:
        vm->valueStack[vm->valueStackTop++] = vm->loopCounter;
        break;
    case 38:
        vm->valueStackTop--;
        vm->loopCounter = vm->valueStack[vm->valueStackTop];
        break;
    case 39: {
        u32 operandBytes = vm->operandDepth << 3;
        MI_CpuCopy8(vm, &vm->valueStack[vm->valueStackTop], operandBytes);
        vm->valueStackTop += operandBytes >> 2;
        vm->valueStack[vm->valueStackTop++] = vm->frameBase;
        vm->valueStack[vm->valueStackTop++] = vm->operandDepth;
        break;
    }
    case 40: {
        s16 k;
        k = vm->valueStackTop - 1;
        vm->valueStackTop = k;
        vm->operandDepth = vm->valueStack[k];
        k = vm->valueStackTop - 1;
        vm->valueStackTop = k;
        vm->frameBase = vm->valueStack[k];
        vm->valueStackTop = vm->valueStackTop - ((u32)(vm->operandDepth << 3) >> 2);
        MI_CpuCopy8(&vm->valueStack[vm->valueStackTop], vm, vm->operandDepth << 3);
        break;
    }
    case 41:
        ScriptVm_PopOperand(&operandB, vm);
        r = ScriptVm_DecodeOperand(vm, &decodedValue, &operandB);
        if (r == 1) {
            vm->intResult = decodedValue;
        } else {
            vm->intResult = _ffix(decodedValue);
        }
        break;
    case 42:
        ScriptVm_PopOperand(&operandB, vm);
        r = ScriptVm_DecodeOperand(vm, &decodedValue, &operandB);
        if (r != 1) {
            vm->floatResultBits = decodedValue;
        } else {
            vm->floatResultBits = _fflt(decodedValue);
        }
        break;
    case 43:
        resultOperand = &vm->operands[vm->operandDepth++];
        resultOperand->kind = 0;
        resultOperand->value = vm->intResult;
        break;
    case 44:
        resultOperand = &vm->operands[vm->operandDepth++];
        resultOperand->kind = 1;
        resultOperand->value = vm->floatResultBits;
        break;
    case 45: {
        s32 k;
        vm->valueStackTop--;
        k = vm->valueStack[vm->valueStackTop];
        if (k == 0) return vm->intResult;
        vm->instructionOffset = k;
        instruction = vm->program + k;
        break;
    }
    case 46:
        ScriptVm_PopOperand(&operandB, vm);
        r = ScriptVm_DecodeOperand(vm, &decodedValue, &operandB);
        resultOperand = &vm->operands[vm->operandDepth++];
        resultOperand->kind = 0;
        if (r == 1) {
            resultOperand->value = decodedValue;
        } else {
            resultOperand->value = _ffix(decodedValue);
        }
        break;
    case 47:
        ScriptVm_PopOperand(&operandB, vm);
        r = ScriptVm_DecodeOperand(vm, &decodedValue, &operandB);
        resultOperand = &vm->operands[vm->operandDepth++];
        resultOperand->kind = 0;
        if (r == 2) {
            resultOperand->value = decodedValue;
        } else {
            resultOperand->value = _fflt(decodedValue);
        }
        break;
    case 48:
        vm->valueStack[vm->valueStackTop++] = vm->instructionOffset;
        vm->instructionOffset += *(s32 *)(instruction + 4);
        goto top;
    case 49: {
        if (vm->nativeCallback == 0) break;
        nativeFunctionId = ((I *)instruction)->h2;
        r = vm->nativeCallback(vm, nativeFunctionId);
        if (r == 1) {
            s32 instructionLength;
            if (((I *)instruction)->opcode != 0x22) {
                instructionLength = ((I *)instruction)->byteLength;
            } else {
                instructionLength = (((I *)instruction)->h2 - 1) * 8 + 12;
            }
            vm->instructionOffset += instructionLength;
            return 1;
        }
        if (r != 0 && r != 3) break;
        return r;
    }
    case 50:
        ScriptVm_PopOperand(&operandB, vm);
        ScriptVm_DecodeOperand(vm, &decodedValue, &operandB);
        vm->valueStack[vm->valueStackTop + ((I *)instruction)->h2] = decodedValue;
        break;
    case 51:
        r = (s32)&vm->valueStack[vm->frameBase + ((I *)instruction)->h4];
        resultOperand = &vm->operands[vm->operandDepth++];
        resultOperand->value = r;
        switch (((I *)instruction)->h6) {
        case 1: case 3: case 4:
            resultOperand->kind = 0x36;
            break;
        case 2:
            resultOperand->kind = 0x37;
            break;
        }
        break;
    case 52:
        r = (s32)&vm->globals[((I *)instruction)->h4];
        resultOperand = &vm->operands[vm->operandDepth++];
        resultOperand->value = r;
        switch (((I *)instruction)->h6) {
        case 1: case 3: case 4:
            resultOperand->kind = 0x36;
            break;
        case 2:
            resultOperand->kind = 0x37;
            break;
        }
        break;
    case 53:
        resultOperand = &vm->operands[vm->operandDepth++];
        resultOperand->kind = 0;
        resultOperand->value = (u32)(instruction + 2);
        break;
    default:
        break;
    }
    {
        s32 instructionLength;
        if (((I *)instruction)->opcode != 0x22) {
            instructionLength = ((I *)instruction)->byteLength;
        } else {
            instructionLength = (((I *)instruction)->h2 - 1) * 8 + 12;
        }
        vm->instructionOffset += instructionLength;
    }
    goto top;
}
