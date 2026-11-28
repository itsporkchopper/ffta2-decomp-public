#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char gScriptBuiltinSelectAiMapObjectFreeAbilityPositionArgumentFormat[];
extern void *gBattleCurrentUnitAiRuntime;
extern s32 Battle_SelectAiMapObjectFreeAbilityPosition(void *, u16 *, s32, s32, u8 *, u8 *, s32);
s32 ScriptBuiltin_SelectAiMapObjectFreeAbilityPosition(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 *A;
    s32 B, C;
    s32 *D, *E, *F, *G;
    s32 H;
    u16 w;
    u8 a0[2];
    u8 a1[2];
    u8 *r4, *r5;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSelectAiMapObjectFreeAbilityPositionArgumentFormat, &A, &B, &C, &D, &E, &F, &G, &H);
    r5 = 0;
    r4 = r5;
    if (D != 0 && E != 0) r4 = a0;
    if (F != 0 && G != 0) r5 = a1;
    w = 0;
    vmView->f208 = Battle_SelectAiMapObjectFreeAbilityPosition(gBattleCurrentUnitAiRuntime, &w, B, C, r4, r5, H);
    *A = w;
    if (r4 != 0) {
        *D = r4[0];
        *E = r4[1];
    }
    if (r5 != 0) {
        *F = r5[0];
        *G = r5[1];
    }
    return 2;
}
