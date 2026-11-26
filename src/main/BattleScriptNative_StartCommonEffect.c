#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptStartCommonEffectArgumentFormat[];
extern u32 Unit_GetProperty(s32, s32);
extern u32 EfxCommon_CreateInstance(u32, u8 *, s32, s32);
extern void EfxCommon_StartSequence(u32, s32);
typedef struct { u8 pad[0x208]; u32 f208; } S;
s32 BattleScriptNative_StartCommonEffect(S *s)
{
    s32 b, a, c, d;
    u32 r;
    u8 buf[1];
    ScriptVm_ReadArguments(s, gBattleScriptStartCommonEffectArgumentFormat, &a, &b, &c, &d);
    if (a == 0) r = 1; else r = Unit_GetProperty(a, 2) & 0xff;
    buf[0] = Unit_GetProperty(b, 2);
    s->f208 = EfxCommon_CreateInstance(r, buf, 1, c);
    EfxCommon_StartSequence(s->f208, d);
    return 2;
}
