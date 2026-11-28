#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetItemIconScreenOffsetArgumentFormat[];
typedef struct { u8 pad[0x22]; u16 h22, h24; } T;
s32 BattleScriptNative_SetItemIconScreenOffset(void *vm, u32 functionId)
{
    T *t;
    s32 a, b;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetItemIconScreenOffsetArgumentFormat, &t, &a, &b);
    t->h22 = a;
    t->h24 = b;
    return 2;
}
