#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211ddac[];
typedef struct { u8 pad[0x28]; u8 b28; } T;
s32 BattleScriptNative_SetItemIconAlpha(void *s)
{
    s32 a;
    T *t;
    ScriptVm_ReadArguments(s, data_0211ddac, &t, &a);
    t->b28 = a;
    return 2;
}
