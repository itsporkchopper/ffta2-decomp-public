#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 EventScript_GetSceneMode(void);
s32 ScriptBuiltin_IsSceneModeTwelve(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = (EventScript_GetSceneMode() == 0xc) ? 1 : 0;
    return 2;
}
