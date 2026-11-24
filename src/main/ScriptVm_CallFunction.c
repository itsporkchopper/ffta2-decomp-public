#include "types.h"
typedef struct { u16 functionId, entryBlockIndex, greaterChildIndex, lesserChildIndex; } N;
typedef struct { u16 functionCount; u16 pad[7]; N functions[1]; } T;
typedef struct {
    u8 pad0[0x200]; s16 pos; u8 pad1[0x12]; s16 save;
    u8 pad2[0xb]; u8 pad3; s32 pc;
} S;
extern void *__alloca(u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern s32 ScriptVm_Run(void *);

s32 ScriptVm_CallFunction(u8 *vm, u32 functionId, s32 preserveFrame) {
    T *program = *(T **)(vm + 0x2c4);
    N *entry;
    N *functions;
    s32 i;
    u8 *savedFrame;
    s32 result;
    if (program->functionCount == 0) return 0;
    functions = program->functions;
    i = 0;
loop:
        entry = &functions[i];
        if (entry->functionId == functionId) {
            savedFrame = 0;
            if (preserveFrame != 0) {
                savedFrame = __alloca(0x2dc);
                MI_CpuCopy8(vm, savedFrame, 0x2dc);
            }
            *(s32 *)(vm + 0x210) = entry->entryBlockIndex << 4;
            result = ScriptVm_Run(vm);
            if (savedFrame != 0) MI_CpuCopy8(savedFrame, vm, 0x2dc);
            *(s16 *)(vm + 0x200) = *(s16 *)(vm + 0x214);
            return result;
        }
        if (functionId > entry->functionId) {
            i = entry->greaterChildIndex;
            if (i != 0xffff) goto loop;
            goto end;
        }
        i = entry->lesserChildIndex;
        if (i != 0xffff) goto loop;
end:
    *(s16 *)(vm + 0x200) = *(s16 *)(vm + 0x214);
    return 0;
}
