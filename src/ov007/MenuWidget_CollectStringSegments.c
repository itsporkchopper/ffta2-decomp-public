#include "types.h"

extern u32 func_02085224(u32 a, u32 b);
extern u32 Text_GetNextSegment(void);

u8 MenuWidget_CollectStringSegments(u32 a, u32 *out, u32 max)
{
    u8 n = 0;
    u32 r = func_02085224(a, 0);
    goto cond;
body:
    out[n] = r;
    n = n + 1;
    if (n >= max) {
        goto done;
    }
    r = Text_GetNextSegment();
cond:
    if (r != 0) goto body;
done:
    return n;
}
