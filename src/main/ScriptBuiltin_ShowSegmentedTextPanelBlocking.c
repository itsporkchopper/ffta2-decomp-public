#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; } G;
extern const char gScriptBuiltinShowSegmentedTextPanelBlockingArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern G *Battle_GetContext(void);
extern void EventMessage_StartSegmentedTextPanelTask(u32);
extern s32 EventMessage_IsSegmentedTextPanelTaskAbsent(void);
s32 ScriptBuiltin_ShowSegmentedTextPanelBlocking(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinShowSegmentedTextPanelBlockingArgumentFormat, &a);
    EventMessage_StartSegmentedTextPanelTask((u8)a);
    goto cond;
body:
    Battle_GetContext()->vt->f(1);
cond:
    if (EventMessage_IsSegmentedTextPanelTaskAbsent() == 0) goto body;
    return 2;
}
