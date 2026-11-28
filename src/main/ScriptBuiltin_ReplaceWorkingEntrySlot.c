#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0x3dd0]; s32 f3dd0; u8 pad2[0x9db8 - 0x3dd4]; u8 f9db8[0xc000 + 0x90c - 0x9db8]; Vt *vt; u8 pad3[0x30]; s32 *f940; } G;
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern G *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const char *, ...);
typedef struct { u8 pad[0xa]; u16 fa; } E;
extern const char gScriptBuiltinReplaceWorkingEntrySlotArgumentFormat[];
s32 ScriptBuiltin_ReplaceWorkingEntrySlot(void *vm, u32 functionId)
{
    s32 a, b;
    E *e;
    ScriptVm_ReadArguments(vm, gScriptBuiltinReplaceWorkingEntrySlotArgumentFormat, &a, &b);
    if (a < 6) {
        e = (E *)Battle_GetContext()->f940[a];
        Battle_GetContext()->f940[a] = b;
        if (e != 0) e->fa &= ~0x200;
    }
    return 2;
}
