#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd78[];
extern u32 Dir_FromDelta(s32, s32);
typedef struct { u8 pad[0x208]; u32 f208; } S;
s32 BattleScriptNative_GetDirectionFromDelta(S *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211dd78, &a, &b);
    s->f208 = Dir_FromDelta((s8)a, (s8)b);
    return 2;
}
