#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

typedef struct { s32 f0; } H;
extern const char gScriptBuiltinRemoveAiAbilityByKeyArgumentFormat[];
extern void *gBattleCurrentUnitAiRuntime;
extern H *Battle_GetCurrentAiAbilityList(void *);
extern s32 List_FindByKey(s32, s32);
extern void List_RemoveAndUpdateHead(H *, s32);
s32 ScriptBuiltin_RemoveAiAbilityByKey(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    void *g = gBattleCurrentUnitAiRuntime;
    s32 a;
    H *h;
    s32 r;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinRemoveAiAbilityByKeyArgumentFormat, &a);
    h = Battle_GetCurrentAiAbilityList(g);
    r = List_FindByKey(h->f0, a);
    if (r != 0) List_RemoveAndUpdateHead(h, r);
    return 2;
}
