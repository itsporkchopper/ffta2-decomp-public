#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0x3dd0]; s32 f3dd0; u8 pad2[0x9db8 - 0x3dd4]; u8 f9db8[0xc000 + 0x90c - 0x9db8]; Vt *vt; u8 pad3[0x30]; s32 *f940; } G;
extern G *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinPreparePartyMenuUnitAndYieldForeverArgumentFormatStorage[];
extern void Battle_SaveAndHideUnitWindows(Vt *, u8 *, u8 *, u8 *, u32 *, u32 *);
extern void EventScript_PreparePartyMenuUnit(s32);
s32 ScriptBuiltin_PreparePartyMenuUnitAndYieldForever(void *vm, u32 functionId)
{
    s32 a;
    u32 d, e;
    u8 c[0x10];
    u8 b1, b0;
    ScriptVm_ReadArguments(vm, gScriptBuiltinPreparePartyMenuUnitAndYieldForeverArgumentFormatStorage, &a);
    Battle_SaveAndHideUnitWindows(Battle_GetContext()->vt, &b1, &b0, c, &d, &e);
    EventScript_PreparePartyMenuUnit(a);
    for (;;) Battle_GetContext()->vt->f(1);
}
