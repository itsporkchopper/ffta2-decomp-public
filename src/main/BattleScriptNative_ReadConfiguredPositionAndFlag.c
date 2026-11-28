#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeReadConfiguredPositionAndFlagArgumentFormat[];
extern s32 Dir_ReadPositionAndTestFlag(u8 *, s32);
s32 BattleScriptNative_ReadConfiguredPositionAndFlag(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    s32 a;
    s32 *b, *c;
    u8 buf[2];
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeReadConfiguredPositionAndFlagArgumentFormat, &a, &b, &c);
    *(s32 *)(vmView + 0x208) = Dir_ReadPositionAndTestFlag(buf, a);
    *b = buf[0];
    *c = buf[1];
    return 2;
}
