#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptNativeCreateFilteredUnitListArgumentFormat[];
extern s32 BattleScript_CollectFilteredUnits(void *, s32);
extern void *Mem_AllocHeap5(u32);
extern void MI_CpuFill8(void *, s32, u32);
typedef struct T { u8 pad[0x114]; u16 unitCount; u8 pad2[0xe]; void *units; } T;
s32 BattleScriptNative_CreateFilteredUnitList(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    T *context;
    s32 filterMask;
    u32 listBytes;
    context = (T *)vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeCreateFilteredUnitListArgumentFormat, &filterMask);
    vmView->intResult = BattleScript_CollectFilteredUnits(0, filterMask);
    context->unitCount = vmView->intResult;
    listBytes = vmView->intResult << 2;
    context->units = Mem_AllocHeap5(listBytes);
    MI_CpuFill8(context->units, 0, listBytes);
    BattleScript_CollectFilteredUnits(context->units, filterMask);
    return 2;
}
