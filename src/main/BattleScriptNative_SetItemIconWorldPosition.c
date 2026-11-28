#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetItemIconWorldPositionArgumentFormat[];
typedef struct { u8 pad[0x1c]; u16 h1c, h1e, h20; } T;
s32 BattleScriptNative_SetItemIconWorldPosition(void *vm, u32 functionId)
{
    s32 a, b, c;
    T *t;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetItemIconWorldPositionArgumentFormat, &t, &a, &b, &c);
    t->h1c = a;
    t->h1e = b;
    t->h20 = c;
    return 2;
}
