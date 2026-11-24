#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211ddb4[];
typedef struct { u8 pad[0x2c]; u32 f2c; } T;
s32 BattleScriptNative_SetItemIconRotation(void *s)
{
    s32 a;
    T *t;
    ScriptVm_ReadArguments(s, data_0211ddb4, &t, &a);
    t->f2c = (u16)a;
    return 2;
}
