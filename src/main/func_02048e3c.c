#include "types.h"
typedef struct { u8 p[4]; u16 a; } S;
extern S *func_020cb59c(s32 i);
BOOL func_02048e3c(u32 v)
{
    s32 i;
    for (i = 0; i < 0x49; i++) {
        S *s = func_020cb59c(i);
        u32 t;
        if (s == 0) break;
        t = s->a;
        if (t < 0xff) {
            if (t == v) return 1;
        }
    }
    return 0;
}
