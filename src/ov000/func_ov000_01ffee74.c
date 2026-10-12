#include "types.h"
typedef struct {
    u8 pad[0xe];
    u16 lo : 4;
    u16 mode : 4;
    u16 rest : 8;
} Obj;
extern s32 func_ov000_01ffe3bc(s32);

s32 func_ov000_01ffee74(Obj *o, s32 base, s32 limit)
{
    s32 d;
    if (limit != 0) {
        switch (o->mode) {
        case 0:
            return base;
        case 1:
            return base + func_ov000_01ffe3bc(limit);
        case 2:
            return base - func_ov000_01ffe3bc(limit);
        case 3:
            return base + func_ov000_01ffe3bc(limit * 2) - limit;
        case 4:
            return base + ((base * func_ov000_01ffe3bc(limit)) >> 12);
        case 5:
        L5:
            d = limit - base;
            if (d == 0) {
                return base;
            }
            return base + func_ov000_01ffe3bc(d);
        }
    } else {
        switch (o->mode) {
        case 4:
            return base;
        case 5:
            goto L5;
        }
    }
    return base;
}
