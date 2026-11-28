#include "types.h"
typedef struct { u8 pad[8]; void *f8; } V;
typedef struct { u8 pad[0x208]; u32 f208; u8 pad2[0xc4]; V *f2d0; } S;
extern const char gBattleScriptNativeGetActionUnitByIndexArgumentFormatStorage[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetActionUnitEntryByIndex(void *, s32);
s32 BattleScriptNative_GetActionUnitByIndex(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    u8 *r;
    V *q = vmView->f2d0;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetActionUnitByIndexArgumentFormatStorage, &a);
    r = Battle_GetActionUnitEntryByIndex(q->f8, a);
    vmView->f208 = r == 0 ? 0 : *(u32 *)(r + 0x10);
    return 2;
}
