#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern const char gScriptBuiltinRunUnitBattleScriptArgumentFormat[];
extern void BattleScript_StartRuntimeLoad(void *, s32);
extern s32 BattleScript_IsRuntimeTaskAbsent(void *);
extern s32 BattleScript_CallFunctionWithUnitArguments(void *, s32, s32);
extern void BattleScript_ReleaseRuntime(void *);
s32 ScriptBuiltin_RunUnitBattleScript(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    u8 buf[16];
    s32 r;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinRunUnitBattleScriptArgumentFormat, &a);
    BattleScript_StartRuntimeLoad(buf, 0);
    goto c;
b:
    (*(T **)(Battle_GetContext() + 0xc90c))->f0c(1);
c:
    if (BattleScript_IsRuntimeTaskAbsent(buf) == 0) goto b;
    r = BattleScript_CallFunctionWithUnitArguments(buf, a, *(u16 *)(Battle_GetContext() + 0xc93e));
    BattleScript_ReleaseRuntime(buf);
    if (r != 0) {
        *(u32 *)(Battle_GetContext() + 0xc930) |= 8;
    }
    return 2;
}
