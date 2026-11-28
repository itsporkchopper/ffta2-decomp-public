#include "types.h"
extern const char gScriptBuiltinGetEntrySlotFormationPositionArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_GetEntrySlotFormationPosition(s32, u8 *, u8 *);
s32 ScriptBuiltin_GetEntrySlotFormationPosition(void *vm, u32 functionId)
{
    u8 pr[2];
    u32 *ac;
    u32 *a10;
    s32 a8;
    ScriptVm_ReadArguments(vm, gScriptBuiltinGetEntrySlotFormationPositionArgumentFormat, &a8, &ac, &a10);
    Battle_GetEntrySlotFormationPosition(a8, &pr[1], &pr[0]);
    *ac = pr[1];
    *a10 = pr[0];
    return 2;
}
