#include "script_vm_native.h"
s32 ScriptVm_DispatchNativeFunction(void *vm, u32 functionId, const ScriptVmNativeEntry *entry, s32 entryCount)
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
