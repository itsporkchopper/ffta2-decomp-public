#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 EventScript_GetSceneMode(void);
s32 ScriptBuiltin_IsSceneModeSixteen(void *vmContext, u32 functionId)
{
    S *s = vmContext;
    s->f208 = EventScript_GetSceneMode() == 0x10;
    return 2;
}
