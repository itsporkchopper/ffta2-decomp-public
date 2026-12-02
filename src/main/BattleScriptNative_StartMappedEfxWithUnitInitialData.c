#include "script_vm.h"
extern const char gBattleScriptNativeStartMappedEfxWithUnitInitialDataArgumentFormat[];
extern u32 Unit_GetProperty(s32, s32);
extern void EfxPool_StartMappedSequenceWithInitialData(s32, s32, u32, u8 *, s32, s32);
typedef struct T { u8 pad[0x110]; s32 handle; } T;
s32 BattleScriptNative_StartMappedEfxWithUnitInitialData(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    T *clientContext = (T *)vmView->clientContext;
    s32 primaryUnit, initialDataUnit, sequenceMapIndex;
    u32 primaryBattleSlot;
    u8 initialDataByte;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeStartMappedEfxWithUnitInitialDataArgumentFormat, &primaryUnit, &initialDataUnit, &sequenceMapIndex);
    primaryBattleSlot = Unit_GetProperty(primaryUnit, 2) & 0xff;
    initialDataByte = Unit_GetProperty(initialDataUnit, 2);
    EfxPool_StartMappedSequenceWithInitialData(clientContext->handle, sequenceMapIndex, primaryBattleSlot, &initialDataByte, 1, 0);
    return 2;
}
