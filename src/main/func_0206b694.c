#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 EventScript_GetSceneResumeFlag(void);
s32 func_0206b694(S *s)
{
    s->f208 = EventScript_GetSceneResumeFlag();
    return 2;
}
