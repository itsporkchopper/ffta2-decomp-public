#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211ddc8[];
typedef struct { u8 pad[0x22]; u16 h22, h24; } T;
s32 BattleScriptNative_SetItemIconScreenOffset(void *s)
{
    T *t;
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211ddc8, &t, &a, &b);
    t->h22 = a;
    t->h24 = b;
    return 2;
}
