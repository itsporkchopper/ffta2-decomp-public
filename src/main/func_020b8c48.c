#include "types.h"

extern s32 *func_020bca88(void);

void func_020b8c48(s32 x)
{
    s32 *t = func_020bca88();
    s32 i;
    if (x == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (x == t[i]) {
            t[i] = 0;
            return;
        }
    i++;
cond:
    if (i < 18) goto body;
}
