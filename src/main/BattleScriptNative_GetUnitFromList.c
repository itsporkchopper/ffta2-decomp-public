#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptNativeGetUnitFromListArgumentFormat[];
typedef struct T { u8 pad[0x114]; u16 unitCount; u8 pad2[0xe]; s32 *units; } T;
s32 BattleScriptNative_GetUnitFromList(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 index;
    T *context = (T *)vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetUnitFromListArgumentFormat, &index);
    if (index >= context->unitCount) vmView->intResult = 0; else vmView->intResult = context->units[index];
    return 2;
}
