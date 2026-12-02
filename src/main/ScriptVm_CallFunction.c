#include "script_vm.h"
extern void *__alloca(u32);
extern void MI_CpuCopy8(void *, void *, u32);

s32 ScriptVm_CallFunction(ScriptVm *scriptVm, u32 functionId, s32 preserveFrame) {
    ScriptVmProgram *program = scriptVm->program;
    ScriptVmFunctionEntry *entry;
    ScriptVmFunctionEntry *functions;
    s32 entryIndex;
    u8 *savedFrame;
    s32 result;
    if (program->functionCount == 0) return 0;
    functions = program->functions;
    entryIndex = 0;
loop:
        entry = &functions[entryIndex];
        if (entry->functionId == functionId) {
            savedFrame = 0;
            if (preserveFrame != 0) {
                savedFrame = __alloca(sizeof(ScriptVm));
                MI_CpuCopy8(scriptVm, savedFrame, sizeof(ScriptVm));
            }
            scriptVm->instructionOffset = entry->entryBlockIndex << 4;
            result = ScriptVm_Run(scriptVm);
            if (savedFrame != 0) MI_CpuCopy8(savedFrame, scriptVm, sizeof(ScriptVm));
            scriptVm->valueStackTop = scriptVm->savedStackTop;
            return result;
        }
        if (functionId > entry->functionId) {
            entryIndex = entry->greaterChildIndex;
            if (entryIndex != 0xffff) goto loop;
            goto end;
        }
        entryIndex = entry->lesserChildIndex;
        if (entryIndex != 0xffff) goto loop;
end:
    scriptVm->valueStackTop = scriptVm->savedStackTop;
    return 0;
}
