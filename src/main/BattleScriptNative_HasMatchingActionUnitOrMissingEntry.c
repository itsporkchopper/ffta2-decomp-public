#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeHasMatchingActionUnitOrMissingEntryArgumentFormatStorage[];
typedef struct { u8 pad[0x10]; u32 f10; } E;
typedef struct { u8 pad[8]; void *f8; u8 pad2[2]; u8 lo : 4; u8 hi : 4; } W;
typedef struct { u8 pad[0x208]; u32 f208; u8 pad2[0xc4]; W *f2d0; } S;
extern E *Battle_GetActionUnitEntryByIndex(void *, s32);
s32 BattleScriptNative_HasMatchingActionUnitOrMissingEntry(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    W *w;
    s32 i;
    w = vmView->f2d0;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeHasMatchingActionUnitOrMissingEntryArgumentFormatStorage, &a);
    i = 0;
    vmView->f208 = 0;
    goto cond;
body:
    {
        E *e = Battle_GetActionUnitEntryByIndex(w->f8, i);
        if (e == 0 || (e != 0 && e->f10 == a)) { vmView->f208 = 1; goto done; }
    }
    i++;
cond:
    if (i < w->lo) goto body;
done:
    return 2;
}
