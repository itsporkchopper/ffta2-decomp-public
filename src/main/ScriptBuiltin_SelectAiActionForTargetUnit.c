#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char gScriptBuiltinSelectAiActionForTargetUnitArgumentFormat[];
extern void *gBattleCurrentUnitAiRuntime;
extern s32 Battle_SelectAiActionForTargetUnit(void *, s32, s32, s32, u8 *, u8 *, s32, s32);
s32 ScriptBuiltin_SelectAiActionForTargetUnit(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 A, B;
    s32 *D, *E, *F, *G;
    s32 C, H, I;
    u8 a0[2];
    u8 a1[2];
    u8 *r4, *r5;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSelectAiActionForTargetUnitArgumentFormat, &A, &B, &C, &D, &E, &F, &G, &H, &I);
    r5 = 0;
    r4 = r5;
    if (D != 0 && E != 0) r4 = a0;
    if (F != 0 && G != 0) r5 = a1;
    vmView->f208 = Battle_SelectAiActionForTargetUnit(gBattleCurrentUnitAiRuntime, A, B, C, r4, r5, H, I);
    if (r4 != 0) {
        *D = r4[0];
        *E = r4[1];
    }
    if (r4 != 0) {
        *F = r5[0];
        *G = r5[1];
    }
    return 2;
}
