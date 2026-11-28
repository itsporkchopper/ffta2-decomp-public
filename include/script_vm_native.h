#ifndef FFTA2_SCRIPT_VM_NATIVE_H
#define FFTA2_SCRIPT_VM_NATIVE_H

#include "types.h"

typedef s32 ScriptVmNativeFunction(void *, u32);
typedef ScriptVmNativeFunction *ScriptVmNativeHandler;

typedef struct {
    u32 functionId;
    ScriptVmNativeHandler callback;
} ScriptVmNativeEntry;

s32 ScriptVm_DispatchNativeFunction(void *vm, u32 functionId, const ScriptVmNativeEntry *entry, s32 entryCount);

#endif
