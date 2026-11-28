#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinAssignTextPanelMessageBlockingArgumentFormat[];
extern s32 UiTextPanel_AssignMessageById(s32, s32, s32);
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
s32 ScriptBuiltin_AssignTextPanelMessageBlocking(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinAssignTextPanelMessageBlockingArgumentFormat, &a, &b);
    for (;;) {
        if (a >= 16) {
            if (UiTextPanel_AssignMessageById(1, a, (u16)b) != 0) break;
        } else {
            if (UiTextPanel_AssignMessageById(0, a, (u16)b) != 0) break;
        }
        (*(T **)(Battle_GetContext() + 0xc90c))->f0c(1);
    }
    return 2;
}
