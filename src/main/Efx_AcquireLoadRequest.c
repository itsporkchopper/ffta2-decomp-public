#include "types.h"
typedef struct { u32 a, b, c, d; } E;
extern E data_021298dc[];
s32 Efx_AcquireLoadRequest(void)
{
    s32 i = 0;
    goto cond;
body:
    if (data_021298dc[i].a == 0) {
        data_021298dc[i].a = 1;
        return i;
    }
    i++;
cond:
    if (i < 8) goto body;
    return -1;
}
