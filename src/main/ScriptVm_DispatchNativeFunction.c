#include "types.h"
typedef struct { u32 functionId; s32 (*callback)(void *, u32); } T;
s32 ScriptVm_DispatchNativeFunction(void *vm, u32 functionId, T *entry, s32 entryCount)
{
    s32 i;
    s32 status;
    status = -1;
    i = 0;
    goto cond;
body:
    if (entry->functionId == functionId) {
        status = entry->callback(vm, functionId);
        goto done;
    }
    i++;
    entry++;
cond:
    if (i < entryCount) goto body;
done:
    return status;
}
