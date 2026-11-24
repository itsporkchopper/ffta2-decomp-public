#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd98[];
typedef struct { u8 pad[0x30]; s32 f30; s32 f34; } T;
s32 BattleScriptNative_SetItemIconScale(void *s)
{
    T *t;
    float x;
    float y;
    float v;
    ScriptVm_ReadArguments(s, data_0211dd98, &t, &x, &y);
    if (x > 0.0f) v = 0.5f + 4096.0f * x; else v = 4096.0f * x - 0.5f;
    t->f30 = (s32)v;
    if (y > 0.0f) v = 0.5f + 4096.0f * y; else v = 4096.0f * y - 0.5f;
    t->f34 = (s32)v;
    return 2;
}
