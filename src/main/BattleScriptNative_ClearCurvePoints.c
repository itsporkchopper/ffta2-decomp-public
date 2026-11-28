#include "types.h"
typedef struct { u8 pad[0xc]; s8 curveEnd, curveStart; } W;
typedef struct { u8 pad[0x2d0]; W *context; } S;
s32 BattleScriptNative_ClearCurvePoints(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    W *context = vmView->context;
    context->curveEnd = 0;
    context->curveStart = 0;
    return 2;
}
