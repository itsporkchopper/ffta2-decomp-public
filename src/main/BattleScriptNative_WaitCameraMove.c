#include "types.h"
extern s32 Battle_GetCameraMoveState(void);
typedef struct { void (*f[4])(s32); } V;
typedef struct { V *yieldTask; } W;
#include "script_vm.h"
s32 BattleScriptNative_WaitCameraMove(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    W *clientContext = vmView->clientContext;
    for (;;) {
        if (Battle_GetCameraMoveState() == 0) break;
        clientContext->yieldTask->f[3](1);
    }
    return 2;
}
