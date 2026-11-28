#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 UiWindow_GetSharedWindowActivityMask(void);
s32 ScriptBuiltin_GetUiActivityMask(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = UiWindow_GetSharedWindowActivityMask();
    return 2;
}
