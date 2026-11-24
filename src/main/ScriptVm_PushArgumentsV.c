#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct {
    u8 pad0[0x200]; s16 valueStackTop; u8 pad1[0x12]; s16 savedStackTop;
    u8 pad2[0xb4]; s32 *valueStack;
} S;

extern s32 _d2f(double);
void ScriptVm_PushArgumentsV(S *vm, const char *fmt, char **argumentCursor) {
    s32 arguments[32];
    s32 argumentCount, i, k;
    if (fmt == 0) return;
    vm->savedStackTop = vm->valueStackTop;
    argumentCount = 0;
    i = 0;
    for (;;) {
        s32 formatCode = fmt[i];
        if (formatCode == 0) break;
        if (formatCode == '%') {
            i++;
            formatCode = fmt[i];
            if (formatCode == 'd') {
                s32 integerArgument = *(s32 *)((*argumentCursor += 4) - 4);
                arguments[argumentCount++] = integerArgument;
            } else if (formatCode == 'f') {
                double floatArgument = *(double *)((*argumentCursor += 8) - 8);
                arguments[argumentCount++] = _d2f(floatArgument);
            }
        }
        i++;
    }
    k = 0;
    goto cond;
body:
    {s32 j = vm->valueStackTop + argumentCount - k; j -= 1; vm->valueStack[j] = arguments[k];}
    k++;
cond:
    if (k < argumentCount) goto body;
    vm->valueStackTop += (s16)argumentCount;
    vm->valueStack[vm->valueStackTop++] = 0;
}
