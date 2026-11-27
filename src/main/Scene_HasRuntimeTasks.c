#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G data_0212ee2c;

s32 Scene_HasRuntimeTasks(void)
{
    G *g = &data_0212ee2c;
    s32 i = 0;
    goto cond;
body:
    if (g->p[i] != 0) return 1;
    i++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
