#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptAddCurvePointArgumentFormat[];
extern u32 _fflt(s32);
typedef struct { u32 x, y, z, w; } CurvePointWordsAccess;
typedef struct { u8 pad[0xc]; s8 curveEnd, curveStart, p[2]; CurvePointWordsAccess points[1]; } CurveContextAccess;
typedef struct { u8 pad[0x208]; s32 result; u8 pad2[0xc4]; CurveContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_AddCurvePoint(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 x, y, z;
    CurveContextAccess *context = vmView->context;
    ScriptVm_ReadArguments(vmView, gBattleScriptAddCurvePointArgumentFormat, &x, &y, &z);
    context->points[context->curveEnd].x = _fflt(x);
    context->points[context->curveEnd].y = _fflt(y);
    context->points[context->curveEnd].z = _fflt(z);
    context->curveEnd++;
    vmView->result = context->curveEnd;
    return 2;
}
