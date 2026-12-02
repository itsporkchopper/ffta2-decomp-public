#include "types.h"
typedef struct { u8 pad[0xc]; s8 curveEnd, curveStart; } W;
#include "script_vm.h"
s32 BattleScriptNative_ClearCurvePoints(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    W *context = vmView->clientContext;
    context->curveEnd = 0;
    context->curveStart = 0;
    return 2;
}
