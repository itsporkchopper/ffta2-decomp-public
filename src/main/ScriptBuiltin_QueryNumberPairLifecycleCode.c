#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern s32 UiWindow_GetNumberPairLifecycleCode(void);
s32 ScriptBuiltin_QueryNumberPairLifecycleCode(void *vmContext, u32 functionId)
{
    S *s = vmContext;
    switch (UiWindow_GetNumberPairLifecycleCode()) {
    case 0:
        s->f208 = 0;
        break;
    case 1:
        s->f208 = 1;
    case 3:
        s->f208 = 2;
    case 4:
        s->f208 = 3;
    case 5:
        s->f208 = 4;
    }
    return 2;
}
