#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0x30]; u8 *f940; } G;
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern G *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinWaitForTextPanelInactiveArgumentFormat[];
extern s32 UiTextPanel_GetStateById(s32);
s32 ScriptBuiltin_WaitForTextPanelInactive(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinWaitForTextPanelInactiveArgumentFormat, &a);
    goto c;
b: Battle_GetContext()->vt->f(1);
c: if (UiTextPanel_GetStateById(a) == 6) goto e;
    if (UiTextPanel_GetStateById(a) != 0) goto b;
e:  return 2;
}
