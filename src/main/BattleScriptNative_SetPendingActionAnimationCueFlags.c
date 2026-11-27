#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de18[];
typedef struct T { u8 pad[0x116]; u16 h116; } T;
s32 BattleScriptNative_SetPendingActionAnimationCueFlags(u8 *s)
{
    T *t = *(T **)(s + 0x2d0);
    s32 a;
    ScriptVm_ReadArguments(s, data_0211de18, &a);
    t->h116 = a;
    t->h116 |= 0x1000;
    return 2;
}
