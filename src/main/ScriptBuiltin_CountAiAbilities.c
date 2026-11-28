#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

typedef struct { s32 f0; s16 f4; } H;
extern void *gBattleCurrentUnitAiRuntime;
extern H *Battle_GetCurrentAiAbilityList(void *);
extern s16 List_Count(s32);
s32 ScriptBuiltin_CountAiAbilities(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    H *h = Battle_GetCurrentAiAbilityList(gBattleCurrentUnitAiRuntime);
    h->f4 = List_Count(h->f0);
    vmView->f208 = h->f4;
    return 2;
}
