#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern const char gScriptBuiltinShowTextPanelBlockingArgumentFormat[];
extern s32 UiTextPanel_Show(s32, s32, s32, s32);
s32 ScriptBuiltin_ShowTextPanelBlocking(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b, c;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinShowTextPanelBlockingArgumentFormat, &a, &b, &c);
    for (;;) {
        if (a >= 16) {
            if (UiTextPanel_Show(1, a, (u16)b, (u8)c) != 0) break;
        } else {
            if (UiTextPanel_Show(0, a, (u16)b, (u8)c) != 0) break;
        }
        (*(T **)(Battle_GetContext() + 0xc90c))->f0c(1);
    }
    return 2;
}
