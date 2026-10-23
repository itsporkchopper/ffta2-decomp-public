#include "types.h"

extern s32 *func_020bca88(void);

void func_020b8c0c(s32 x)
{
    s32 *t = func_020bca88();
    s32 i;
    if (x == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (t[i] == 0) {
            t[i] = x;
            return;
        }
    i++;
cond:
    if (i < 18) goto body;
}
