#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptNativeCreatePooledEfxForUnitArgumentFormat[];
extern s32 Efx_RequestUnitTransitionResource(void);
extern s32 Efx_RequestDelayedUnitTransitionResource(void);
extern void Efx_WaitForHandleReadyOrAbsent(s32, s32);
extern u32 Unit_GetProperty(s32, s32);
extern void EfxPool_CreateInstanceWithInitialData(s32, u8 *, s32);
s32 BattleScriptNative_CreatePooledEfxForUnit(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 *clientContext = vmView->clientContext;
    s32 delayedRequestMode, initialDataUnit;
    u8 initialDataByte;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeCreatePooledEfxForUnitArgumentFormat, &delayedRequestMode, &initialDataUnit);
    if (delayedRequestMode == 0) vmView->intResult = Efx_RequestUnitTransitionResource(); else vmView->intResult = Efx_RequestDelayedUnitTransitionResource();
    Efx_WaitForHandleReadyOrAbsent(vmView->intResult, *clientContext);
    initialDataByte = Unit_GetProperty(initialDataUnit, 2);
    EfxPool_CreateInstanceWithInitialData(vmView->intResult, &initialDataByte, 1);
    return 2;
}
