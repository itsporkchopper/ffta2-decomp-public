#include "types.h"
typedef struct { u32 used, b, c, d; } E;
extern E gEfxFirstLoadRequestInUse[];
s32 Efx_AcquireLoadRequest(void)
{
    s32 i = 0;
    goto cond;
body:
    if (gEfxFirstLoadRequestInUse[i].used == 0) {
        gEfxFirstLoadRequestInUse[i].used = 1;
        return i;
    }
    i++;
cond:
    if (i < 8) goto body;
    return -1;
}
