#include "types.h"
#pragma opt_common_subs off

typedef struct { u8 pad[3]; u8 a; u8 b; u8 c; } E;

extern u8 *func_020cb888(s32 a);
extern E *func_020cb494(s32 i);
extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);

s32 func_020b7e14(s32 a, s32 b, s32 c, s32 d, s32 *out)
{
    u8 *p;
    E *e;
    u8 v;
    u8 eb;
    s32 i;
    s32 found;

    p = func_020cb888(d);
    found = 0;
    if (UnitData_GetProperty(found, c, 0x8a) == 0) {
        if (p[0] == c) found = 1;
        if (p[1] == c) found = 1;
        if (p[2] == c) found = 1;
        if (p[3] == c) found = 1;
        if (found == 0) {
            goto ret0;
        }
        if (out != 0) {
            *out = 1;
        }
        return found;
    }
    i = found;
    goto cond;
body:
    e = func_020cb494(i);
    v = e->a;
    if (a == UnitData_GetProperty(0, v, 0x5a)) {
        eb = e->b;
        if (eb == 0 && e->c == 0) {
            goto hit;
        }
        if (b != 0) {
            if (b == 0xff || b == eb || b == e->c) {
hit:
                if (p[0] == v) found = 1;
                if (p[1] == v) found = 1;
                if (p[2] == v) found = 1;
                if (p[3] == v) found = 1;
                if (found != 0) {
                    if (v == c) {
                        if (out != 0) {
                            *out = 1;
                        }
                    }
                    return found;
                }
            }
        }
    }
    i++;
cond:
    if (i < 0x42) goto body;
ret0:
    return 0;
}
