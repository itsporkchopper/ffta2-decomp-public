#pragma opt_lifetimes off
#include "types.h"

typedef struct { u8 pad[3]; u8 a; u8 b; u8 c; } E;

extern E *func_020cb494(s32 i);
extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);
extern s32 func_020bc620(s32 a, s32 b);

s32 func_020b81f0(s32 a, s32 b, s32 c)
{
    s32 z;
    E *e;
    s32 i;
    u8 v;

    z = i = 0;
    goto cond;
body:
    e = func_020cb494(i);
    v = e->a;
    if (a == UnitData_GetProperty(z, v, 0x5a)) {
        if (e->b == 0 && e->c == 0) {
            goto hit;
        }
        if (b != 0) {
            if (b == e->b || b == e->c) {
hit:
                if (func_020bc620((u8)UnitData_GetProperty(0, v, 0x7a), c) >= 0) {
                    return v;
                }
            }
        }
    }
    i++;
cond:
    if (i < 0x42) goto body;
    return 0xff;
}
