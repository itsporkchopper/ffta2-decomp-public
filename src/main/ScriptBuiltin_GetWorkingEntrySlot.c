#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0x30]; u8 *f940; } G;
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern G *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinGetWorkingEntrySlotArgumentFormat[];
s32 ScriptBuiltin_GetWorkingEntrySlot(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetWorkingEntrySlotArgumentFormat, &a);
    vmView->f208 = 0;
    if (a < 6) vmView->f208 = ((s32 *)Battle_GetContext()->f940)[a];
    return 2;
}
