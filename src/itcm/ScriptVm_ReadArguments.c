#include "types.h"
typedef struct { u8 pad[0x200]; s16 valueStackTop; u8 pad1[0xc6]; s32 *globals; s32 *valueStack; } Ctx;
extern char *func_02014234(char *, s32);
void ScriptVm_ReadArguments(Ctx *vm, char *fmt, ...) {
    s32 **outputArgumentCursor = (s32 **)(((u32)&fmt & ~3) + 4);
    s32 i = 1;
    s32 *outputValue;
    s32 v;
    char *formatCursor = fmt;
    goto cond;
body:
    formatCursor = func_02014234(formatCursor, '%');
    if (formatCursor == NULL) { return; }
    switch (*++formatCursor) {
    case 'd':
        outputArgumentCursor++;
        outputValue = ((s32 *volatile *)outputArgumentCursor)[-1];
        outputValue[0] = vm->valueStack[vm->valueStackTop - i];
        break;
    case 'f':
        outputArgumentCursor++;
        outputValue = ((s32 *volatile *)outputArgumentCursor)[-1];
        outputValue[0] = vm->valueStack[vm->valueStackTop - i];
        break;
    }
    i++;
cond:
    if (formatCursor != NULL) { goto body; }
}
