#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeStartMappedEfxWithUnitInitialDataArgumentFormat[];
extern u32 Unit_GetProperty(s32, s32);
extern void EfxPool_StartMappedSequenceWithInitialData(s32, s32, u32, u8 *, s32, s32);
typedef struct T { u8 pad[0x110]; s32 f110; } T;
s32 BattleScriptNative_StartMappedEfxWithUnitInitialData(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    T *t = *(T **)(vmView + 0x2d0);
    s32 a, b, c;
    u32 r;
    u8 v;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeStartMappedEfxWithUnitInitialDataArgumentFormat, &a, &b, &c);
    r = Unit_GetProperty(a, 2) & 0xff;
    v = Unit_GetProperty(b, 2);
    EfxPool_StartMappedSequenceWithInitialData(t->f110, c, r, &v, 1, 0);
    return 2;
}
