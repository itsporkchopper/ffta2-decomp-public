#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetPendingActionAnimationCueFlagsArgumentFormatStorage[];
typedef struct T { u8 pad[0x116]; u16 h116; } T;
s32 BattleScriptNative_SetPendingActionAnimationCueFlags(void *vmContext, u32 functionId)
{
    u8 *s = vmContext;
    T *t = *(T **)(s + 0x2d0);
    s32 a;
    ScriptVm_ReadArguments(s, gBattleScriptNativeSetPendingActionAnimationCueFlagsArgumentFormatStorage, &a);
    t->h116 = a;
    t->h116 |= 0x1000;
    return 2;
}
