#include "types.h"
typedef struct { u16 id; u8 pad; s8 n; } E;
extern E *func_020f1220(void);
s32 func_020f1bb8(void)
{
    E *p = func_020f1220();
    s32 i = 0;
    goto cond;
body:
    if (p->id != 0) {
        if (p->n > 0) {
            if (p->id >= 1 && p->id <= 0x19b) return 1;
        }
    }
    i++;
    p++;
cond:
    if (i < 0x27b) goto body;
    return 0;
}
