#include "script_vm.h"
extern void Mem_Free(void *);
typedef struct T { u8 pad[0x124]; void *units; } T;
s32 BattleScriptNative_DestroyUnitList(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    T *context = (T *)vmView->clientContext;
    if (context->units != 0) {
        Mem_Free(context->units);
        context->units = 0;
    }
    return 2;
}
