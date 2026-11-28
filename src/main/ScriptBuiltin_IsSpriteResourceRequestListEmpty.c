#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0x3dd0]; s32 f3dd0; u8 pad2[0x9db8 - 0x3dd4]; u8 f9db8[0xc000 + 0x90c - 0x9db8]; Vt *vt; u8 pad3[0x30]; s32 *f940; } G;
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern G *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_IsSpriteResourceRequestListEmpty(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = 0;
    if (Battle_GetContext()->f3dd0 == 0) vmView->f208 = 1;
    return 2;
}
