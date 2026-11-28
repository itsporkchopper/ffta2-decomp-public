#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 EventScript_GetSceneResumeFlag(void);
s32 ScriptBuiltin_GetSceneResumeFlag(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = EventScript_GetSceneResumeFlag();
    return 2;
}
