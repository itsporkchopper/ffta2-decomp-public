#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeStartEffectSequenceWithParametersArgumentFormat[];
extern void MI_CpuFill8(void *, s32, u32);
extern u8 Unit_GetProperty(void *, s32);
extern void EfxPool_StartSequenceWithParameters(void *);
typedef struct { u8 pad[0x110]; void *f110; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
typedef struct { void *f0; u8 b4, b5, b6, b7; u8 flag : 1; u8 rest : 7; u8 p[3]; } T;
s32 BattleScriptNative_StartEffectSequenceWithParameters(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    s32 c, d;
    T t;
    W *w = vmView->f2d0;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeStartEffectSequenceWithParametersArgumentFormat, &a, &b, &c, &d);
    MI_CpuFill8(&t, 0, 12);
    t.f0 = w->f110;
    t.b4 = a;
    if (b == 0) {
        t.b5 = 0;
    } else {
        t.b5 = Unit_GetProperty((void *)b, 2);
        t.flag = 1;
    }
    t.b6 = c;
    t.b7 = d;
    EfxPool_StartSequenceWithParameters(&t);
    return 2;
}
