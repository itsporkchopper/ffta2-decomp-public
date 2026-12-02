#include "script_vm.h"
extern char *strchr(const char *, s32);
void ScriptVm_ReadArguments(ScriptVm *vm, const char *fmt, ...) {
    s32 **outputArgumentCursor = (s32 **)(((u32)&fmt & ~3) + 4);
    s32 i = 1;
    s32 *outputValue;
    s32 v;
    const char *formatCursor = fmt;
    goto cond;
body:
    formatCursor = strchr(formatCursor, '%');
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
