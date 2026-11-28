#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeCreatePooledEfxForUnitArgumentFormat[];
extern s32 Efx_RequestUnitTransitionResource(void);
extern s32 Efx_RequestDelayedUnitTransitionResource(void);
extern void Efx_WaitForHandleReadyOrAbsent(s32, s32);
extern u32 Unit_GetProperty(s32, s32);
extern void EfxPool_CreateInstanceWithInitialData(s32, u8 *, s32);
typedef struct S { u8 pad0[0x208]; s32 f208; u8 pad1[0xc4]; s32 *f2d0; } S;
s32 BattleScriptNative_CreatePooledEfxForUnit(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 *t = vmView->f2d0;
    s32 a, b;
    u8 v;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeCreatePooledEfxForUnitArgumentFormat, &a, &b);
    if (a == 0) vmView->f208 = Efx_RequestUnitTransitionResource(); else vmView->f208 = Efx_RequestDelayedUnitTransitionResource();
    Efx_WaitForHandleReadyOrAbsent(vmView->f208, *t);
    v = Unit_GetProperty(b, 2);
    EfxPool_CreateInstanceWithInitialData(vmView->f208, &v, 1);
    return 2;
}
