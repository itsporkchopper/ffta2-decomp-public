#include "script_vm_native.h"
s32 ScriptVm_DispatchNativeFunction(void *vm, u32 functionId, const ScriptVmNativeEntry *entry, s32 entryCount)
{
    s32 entryIndex;
    s32 status;
    status = -1;
    entryIndex = 0;
    goto cond;
body:
    if (entry->functionId == functionId) {
        status = entry->callback(vm, functionId);
        goto done;
    }
    entryIndex++;
    entry++;
cond:
    if (entryIndex < entryCount) goto body;
done:
    return status;
}
