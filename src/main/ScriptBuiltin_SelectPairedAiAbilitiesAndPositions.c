#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
typedef struct { u16 pad0[5]; u16 pad : 4; u16 f4 : 1; } X;
extern const char gScriptBuiltinSelectPairedAiAbilitiesAndPositionsArgumentFormat[];
extern S *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_SelectPairedAiAbilitiesAndPositions(void *, s32, s32, s32, u16 *, u16 *, u8 *, u8 *, u8 *, s32);
s32 ScriptBuiltin_SelectPairedAiAbilitiesAndPositions(S *s)
{
    s32 B, C, L, A;
    s32 *D, *E, *F, *G, *H, *I, *J, *K;
    u16 w30;
    u16 w2e;
    u8 a0[2];
    u8 a1[2];
    u8 a2[2];
    u8 *r4, *r5, *r6;
    ScriptVm_ReadArguments(s, gScriptBuiltinSelectPairedAiAbilitiesAndPositionsArgumentFormat, &A, &B, &C, &D, &E, &F, &G, &H, &I, &J, &K, &L);
    r4 = E == 0 ? 0 : a0;
    r5 = G == 0 ? 0 : a1;
    r6 = J == 0 ? 0 : a2;
    ((X *)gBattleCurrentUnitAiRuntime)->f4 = 1;
    s->f208 = Battle_SelectPairedAiAbilitiesAndPositions(gBattleCurrentUnitAiRuntime, A, B, C, &w30, &w2e, r4, r5, r6, L);
    *D = w30;
    *I = w2e;
    if (r4 != 0) {
        *E = r4[0];
        *F = r4[1];
    }
    if (r5 != 0) {
        *G = r5[0];
        *H = r5[1];
    }
    if (r6 != 0) {
        *J = r6[0];
        *K = r6[1];
    }
    return 2;
}
