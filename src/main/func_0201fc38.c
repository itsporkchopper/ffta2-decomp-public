#pragma opt_strength_reduction off
#include "types.h"

typedef struct {
    s8 state;
    u8 f1;
    u8 idx;
    u8 type;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
} Ent;
extern Ent data_0212622c[];

extern void func_0201fa3c(u32 a, u32 *x, u32 *y, u32 *z);

Ent *func_0201fc38(u32 a, u32 b)
{
    s32 i = 0;
    Ent *e;
    u32 s[2];
    u32 v;
    goto cond;
body:
    e = &data_0212622c[i];
    if (data_0212622c[i].state == 0) {
        e->idx = i;
        func_0201fa3c(a, &s[1], &e->f4, &s[0]);
        if (s[0] != 0) {
            e->f8 = s[0];
            e->type = 8;
            e->fc = s[1];
        } else {
            e->f8 = s[1];
            e->type = 0;
            e->fc = 0;
        }
        e->state = 1;
        e->f1c = 0;
        e->f1 = 1;
        return e;
    }
    i++;
cond:
    if (i < 0x60) goto body;
    return 0;
}
