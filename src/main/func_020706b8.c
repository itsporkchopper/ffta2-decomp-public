#include "types.h"
typedef struct {
    u32 flags;
    s32 f4;
    s32 f8;
    u8 pad[0x1c];
    u32 f28_0 : 4;
    u32 on : 1;
} E;
#pragma opt_strength_reduction off
void func_020706b8(E *e, s32 n, s16 *x, s16 *y)
{
    s32 i;
    *x = 0;
    *y = 0;
    for (i = 0; i < n; i++) {
        if (!e[i].on) {
            if (e[i].flags & 1) {
                if (e[i].flags & 4) *x += e[i].f8;
                if (e[i].flags & 8) *y += e[i].f8;
            }
            if (e[i].flags & 2) {
                if (e[i].flags & 4) *x -= e[i].f8;
                if (e[i].flags & 8) *y -= e[i].f8;
            }
        }
    }
}
