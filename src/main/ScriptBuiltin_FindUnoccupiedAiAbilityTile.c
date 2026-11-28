#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char gScriptBuiltinFindUnoccupiedAiAbilityTileArgumentFormat[];
extern void *gBattleCurrentUnitAiRuntime;
extern s32 Battle_FindUnoccupiedAiAbilityTile(void *, u16, s32, u8 *);
s32 ScriptBuiltin_FindUnoccupiedAiAbilityTile(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    void *g = gBattleCurrentUnitAiRuntime;
    s32 A, B;
    s32 *C, *D;
    u8 a0[2];
    u8 *r5;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindUnoccupiedAiAbilityTileArgumentFormat, &A, &B, &C, &D);
    r5 = 0;
    if (C != 0 && D != 0) r5 = a0;
    vmView->f208 = Battle_FindUnoccupiedAiAbilityTile(g, A, B, r5);
    if (r5 != 0) {
        *C = r5[0];
        *D = r5[1];
    }
    return 2;
}
