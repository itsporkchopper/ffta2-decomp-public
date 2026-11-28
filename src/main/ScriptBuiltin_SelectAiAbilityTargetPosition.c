#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
typedef struct { u8 pad0[4]; u8 f4, f5; u8 pad1[0x22]; s32 arr[18]; s16 f70; } G;
extern const char gScriptBuiltinSelectAiAbilityTargetPositionArgumentFormat[];
extern G *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_SelectAiAbilityTargetPositionAndMarkFailure(G *, u16, s32, s32, s32, u8 *, u8 *, u8 *, u8 *);
s32 ScriptBuiltin_SelectAiAbilityTargetPosition(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    G *g = gBattleCurrentUnitAiRuntime;
    s32 A, B, C, D;
    s32 *E, *F, *G_, *H;
    s32 flag;
    u8 pd[2];
    u8 pc[2];
    u8 pb[2];
    u8 pa[2];
    s32 i, res;
    u8 *r6;
    u8 *r7;
    u8 *r8;
    pd[0] = g->f4;
    pd[1] = g->f5;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSelectAiAbilityTargetPositionArgumentFormat, &A, &B, &C, &D, &E, &F, &G_, &H);
    r8 = 0;
    r7 = r8;
    r6 = r8;
    if (E != 0 && F != 0) r7 = pb;
    if (G_ != 0 && H != 0) {
        r8 = pa;
        r6 = pc;
    }
    pc[1] = 0xff;
    pc[0] = 0xff;
    vmView->f208 = 0;
    flag = 1;
    i = 0;
    goto cond;
body:
    res = Battle_SelectAiAbilityTargetPositionAndMarkFailure(g, (u16)A, g->arr[i], B, C, r7, r8, pd, r6);
    if (res < -1) goto after;
    if (res == -1) goto next;
    vmView->f208 = res;
    if (res == 2) {
        *E = r7[0];
        flag = 0;
        *F = r7[1];
        goto after;
    }
    if (res == 1) {
        *E = r7[0];
        flag = 0;
        *F = r7[1];
        *G_ = r8[0];
        *H = r8[1];
        goto after;
    }
next:
    i++;
cond:
    if (i < D && i < g->f70) goto body;
after:
    if (flag != 0 && pc[0] != 0xff) {
        *G_ = pc[0];
        *H = pc[1];
        vmView->f208 = 3;
    }
    return 2;
}
