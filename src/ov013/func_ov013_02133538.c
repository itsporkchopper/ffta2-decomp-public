#include "types.h"

extern s32 data_ov013_0213c20c[];
extern s32 func_ov013_02133330(s32 i);

s32 func_ov013_02133538(void)
{
    s32 r = 0;
    s32 i = 1;
    goto cond;
body:
    if (data_ov013_0213c20c[i] != 0) {
        r = func_ov013_02133330(i);
    }
    i++;
cond:
    if (i < 0x10) goto body;
    return r;
}
