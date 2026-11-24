#pragma opt_lifetimes off
#include "types.h"

typedef struct { u8 pad[3]; u8 a; u8 b; u8 c; } E;

extern E *func_020cb494(s32 i);
extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);

s32 func_020b801c(s32 a, s32 b, s32 c)
{
    s32 z;
    E *e;
    s32 i;
    u8 v;
    s32 w;

    z = i = 0;
    goto cond;
body:
    e = func_020cb494(i);
    v = e->a;
    if (a == UnitData_GetProperty(z, v, 0x5a)) {
        if (e->b == 0 && e->c == 0) {
            goto hit;
        }
        if (b == 0xff || b == e->b || b == e->c) {
            if (b != 0) {
hit:
                w = (u8)UnitData_GetProperty(0, v, 0x7a);
                if (w == c) {
                    return 1;
                }
            }
        }
    }
    i++;
cond:
    if (i < 0x42) goto body;
    return 0;
}
