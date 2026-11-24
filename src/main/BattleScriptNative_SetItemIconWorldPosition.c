#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dda0[];
typedef struct { u8 pad[0x1c]; u16 h1c, h1e, h20; } T;
s32 BattleScriptNative_SetItemIconWorldPosition(void *s)
{
    s32 a, b, c;
    T *t;
    ScriptVm_ReadArguments(s, data_0211dda0, &t, &a, &b, &c);
    t->h1c = a;
    t->h1e = b;
    t->h20 = c;
    return 2;
}
