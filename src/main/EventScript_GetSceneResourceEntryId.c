#include "types.h"
typedef struct { s32 f[8]; u16 h20; } G;
extern G gEventResources;
u32 EventScript_GetSceneResourceEntryId(void)
{
    u32 r = gEventResources.h20;
    if (r == 0 || r == 0xffff) r = 0;
    return r;
}
