#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char gScriptBuiltinFindAiDestinationByUnitDistanceArgumentFormat[];
extern void *gBattleCurrentUnitAiRuntime;
extern s32 Battle_FindAiDestinationByUnitDistance(void *, s32, u8 *);
s32 ScriptBuiltin_FindAiDestinationByUnitDistance(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 *P, *Q;
    s32 X;
    u8 a0[2];
    u8 *r4;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindAiDestinationByUnitDistanceArgumentFormat, &X, &P, &Q);
    r4 = 0;
    if (P != 0 && Q != 0) r4 = a0;
    vmView->f208 = Battle_FindAiDestinationByUnitDistance(gBattleCurrentUnitAiRuntime, X, r4);
    if (r4 != 0) {
        *P = r4[0];
        *Q = r4[1];
    }
    return 2;
}
