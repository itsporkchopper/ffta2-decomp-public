#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0x30]; u8 *f940; } G;
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern G *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinTryShowUnitMessageAndWaitArgumentFormat[];
extern s32 EventMessage_IsUnitEligibleForGroup51Message(s32, s32);
extern void EventMessage_StartScriptGroup51UnitMessageTask(s32, s32);
extern s32 EventMessage_IsUnitMessageTaskAbsent(void);
s32 ScriptBuiltin_TryShowUnitMessageAndWait(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinTryShowUnitMessageAndWaitArgumentFormat, &a);
    if (EventMessage_IsUnitEligibleForGroup51Message(a, 0) != 0) {
        EventMessage_StartScriptGroup51UnitMessageTask(a, 0);
        goto c;
    b: Battle_GetContext()->vt->f(1);
    c: if (EventMessage_IsUnitMessageTaskAbsent() == 0) goto b;
    }
    return 2;
}
