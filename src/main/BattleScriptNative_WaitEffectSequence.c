#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de8c[];
extern s32 Efx_IsHandleSequenceActive(s32, s32);
typedef struct V { u8 pad[0xc]; void (*f)(s32); } V;
s32 BattleScriptNative_WaitEffectSequence(u8 *s)
{
    V **t = *(V ***)(s + 0x2d0);
    s32 a, b;
    s32 k;
    ScriptVm_ReadArguments(s, data_0211de8c, &a, &b);
    switch (b) {
    case 1: k = 1; break;
    case 2: k = 2; break;
    default: k = 3; break;
    }
    goto c;
bd:
    (*t)->f(1);
c:
    if (Efx_IsHandleSequenceActive(a, k) != 0) goto bd;
    return 2;
}
