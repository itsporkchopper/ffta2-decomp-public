#include "types.h"
extern void Efx_RequestHandleRelease(s32);
typedef struct { u8 pad[0x110]; s32 f110; } W;
#include "script_vm.h"
s32 BattleScriptNative_RequestCurrentEffectRelease(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    Efx_RequestHandleRelease(((W *)vmView->clientContext)->f110);
    return 2;
}
