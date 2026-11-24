#include "types.h"
typedef struct N { struct N *next; u32 pad[3]; s32 task; } N;
extern void Task_Kill(s32);
extern void Mem_Free(void *);
s32 ScriptVm_Destroy(u8 *vm) {
    N *functionTaskRecord;
    s32 program;
    program = *(s32 *)(vm + 0x2c4);
    functionTaskRecord = *(N **)(vm + 0x220);
    goto cond;
body:
    Task_Kill(functionTaskRecord->task);
    functionTaskRecord = functionTaskRecord->next;
cond:
    if (functionTaskRecord != 0) goto body;
    Mem_Free(vm);
    return program;
}
