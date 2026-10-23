#include "types.h"
typedef struct { void *f0; u32 f4; void *f8; u32 fc; } E;
extern E data_0212f2cc[];
extern s32 func_02020000(void *p);
extern void func_0201ffe8(void *p);
s32 func_020a5178(void)
{
    E *t;
    s32 i;
    u32 z;
    i = 0;
    t = data_0212f2cc;
    z = i;
    goto cond;
body:
    if (t[i].f0 != 0) {
        if (func_02020000(t[i].f0) != 0) {
            func_0201ffe8(t[i].f0);
            t[i].f0 = (void *)z;
        } else {
            return 0;
        }
    }
    i++;
cond:
    if (i < 5) goto body;
    return 1;
}
