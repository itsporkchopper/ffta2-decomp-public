#include "types.h"

typedef struct {
    u8 pad0[0x8];
    u32 w[6];
    u8 pad1[0x7c - 0x20];
} E;
typedef struct {
    u8 pad0[0x82];
    volatile u8 b82; u8 b83;
    u8 pad1[0xcc - 0x84];
    E e[1];
} S;
extern S *data_ov007_02142960;

#pragma opt_strength_reduction off
u32 func_ov007_021358a0(u32 id)
{
    S *p;
    s32 j, i, z;
    E *e;
    if (id == 0) {
        return 0;
    }
    p = data_ov007_02142960;
    if (p == 0) {
        return 0;
    }
    z = i = 0;
    goto ocond;
obody:
    if (i != p->b83) {
        e = &p->e[i];
        j = z;
        goto icond;
ibody:
        if (id == e->w[j]) {
            return 1;
        }
        j++;
icond:
        if (j < 6) goto ibody;
    }
    i++;
ocond:
    if (i < p->b82) goto obody;
    return 0;
}
#pragma opt_strength_reduction reset
