#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinSelectAiActionAbilityAndPositionArgumentFormat[];
extern S *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_SelectAiActionAbilityAndPosition(void *, s32, s32, s32, u16 *, u8 *, u8 *);
s32 ScriptBuiltin_SelectAiActionAbilityAndPosition(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b, c;
    s32 *p0, *p1, *p2, *p3, *p4;
    u8 *r4, *r5;
    u16 v;
    u8 arr1[2];
    u8 arr2[2];
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSelectAiActionAbilityAndPositionArgumentFormat, &a, &b, &c, &p0, &p1, &p2, &p3, &p4);
    r4 = 0;
    r5 = r4;
    if (p1 != 0 && p2 != 0) r4 = arr1;
    if (p3 != 0 && p4 != 0) r5 = arr2;
    vmView->f208 = Battle_SelectAiActionAbilityAndPosition(gBattleCurrentUnitAiRuntime, a, b, c, &v, r4, r5);
    if (r4 != 0) {
        *p1 = r4[0];
        *p2 = r4[1];
    }
    if (r5 != 0) {
        *p3 = r5[0];
        *p4 = r5[1];
    }
    if (p0 != 0) *p0 = v;
    return 2;
}
