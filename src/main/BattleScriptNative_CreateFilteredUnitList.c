#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeCreateFilteredUnitListArgumentFormat[];
extern s32 BattleScript_CollectFilteredUnits(void *, s32);
extern void *Mem_AllocHeap5(u32);
extern void MI_CpuFill8(void *, s32, u32);
typedef struct S { u8 pad0[0x208]; s32 result; u8 pad1[0xc4]; u8 *context; } S;
typedef struct T { u8 pad[0x114]; u16 unitCount; u8 pad2[0xe]; void *units; } T;
s32 BattleScriptNative_CreateFilteredUnitList(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    T *context;
    s32 filterMask;
    u32 listBytes;
    context = (T *)vmView->context;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeCreateFilteredUnitListArgumentFormat, &filterMask);
    vmView->result = BattleScript_CollectFilteredUnits(0, filterMask);
    context->unitCount = vmView->result;
    listBytes = vmView->result << 2;
    context->units = Mem_AllocHeap5(listBytes);
    MI_CpuFill8(context->units, 0, listBytes);
    BattleScript_CollectFilteredUnits(context->units, filterMask);
    return 2;
}
