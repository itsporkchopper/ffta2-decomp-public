#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd20[];
typedef struct { u8 pad[0x10]; u16 h10, h12, h14; } T;
s32 BattleScriptNative_SetDropItemWorldPosition(void *s)
{
    T *t;
    s32 a, b, c;
    ScriptVm_ReadArguments(s, data_0211dd20, &t, &a, &b, &c);
    t->h10 = a;
    t->h12 = b;
    t->h14 = c;
    return 2;
}
