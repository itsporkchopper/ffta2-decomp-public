#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd2c[];
typedef struct { u8 pad[0x2e]; u8 b2e; } T;
s32 BattleScriptNative_SetDropItemAlpha(void *s)
{
    T *t;
    s32 a;
    ScriptVm_ReadArguments(s, data_0211dd2c, &t, &a);
    t->b2e = a;
    return 2;
}
