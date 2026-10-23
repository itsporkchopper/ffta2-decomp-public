#include "types.h"

typedef struct {
    u32 pad : 17;
    u32 b17 : 1;
    u32 b18 : 1;
} W;

extern W *func_020ba37c(s32 i);

void func_02096050(void)
{
    s32 i;
    W *w;

    i = 0;
    goto cond;
body:
    w = func_020ba37c(i);
    if (w != 0) {
        w->b18 = w->b17;
    }
    i++;
cond:
    if (i < 0x18) goto body;
}
