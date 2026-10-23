#include "types.h"
typedef struct { u16 id; u8 pad; s8 n; } E;
extern E *func_020f1220(void);
s32 func_020f1a04(void)
{
    E *p = func_020f1220();
    s32 i;
    s32 c;
    i = c = 0;
    goto cond;
body:
    if (p->id != 0) {
        if (p->n > 0) c++;
    }
    i++;
    p++;
cond:
    if (i < 0x27b) goto body;
    return c;
}
