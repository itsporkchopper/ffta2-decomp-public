#include "types.h"
#pragma opt_propagation off

typedef struct {
    u8 pad0[0xd4];
    u32 w[6];
} E;
typedef struct {
    u8 pad0[0x82];
    volatile u8 b82; u8 b83;
} S;
extern S *gClanPubWindow;

#pragma opt_strength_reduction off
u32 ClanPub_HasValueInOtherEntries(u32 id)
{
    E *q;
    s32 z;
    s32 i;
    s32 j;
    S *p;
    if (id == 0) {
        return 0;
    }
    p = gClanPubWindow;
    if (p == 0) {
        return 0;
    }
    z = i = 0;
    goto ocond;
obody:
    if (i != p->b83) {
        q = (E *)((u8 *)p + i * 0x7c);
        j = z;
        goto icond;
ibody:
        if (id == q->w[j]) {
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

#pragma opt_propagation reset
