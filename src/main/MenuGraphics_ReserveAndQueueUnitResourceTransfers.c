#include "types.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
typedef struct { u8 used; u8 p1[3]; void *key; u32 f8; u32 fc; } E16;
extern E16 *gMenuGraphicsUnitResourceState;
typedef struct { u8 pad[0x14]; s32 f14; } H;
extern H gMenuGraphicsSubDisplayTransitionOffsetX;
extern void TransferQueue_Push(s32 a, u32 b, void *c, u32 d);
void MenuGraphics_ReserveAndQueueUnitResourceTransfers(void *key)
{
    u8 *c;
    u8 *b;
    E16 *ent;
    s32 i;
    ent = 0;
    if (key == 0) return;
    i = 0;
    goto c1;
b1:
    {
        E16 *e = &gMenuGraphicsUnitResourceState[i];
        if (*((u8 *)gMenuGraphicsUnitResourceState + (i << 4)) == 0) {
            e->used = 1;
            ent = e;
            e->key = key;
            goto d1;
        }
    }
    i++;
c1:
    if (i < 9) goto b1;
d1:
    {
    i = 0;
    goto c2;
b2:
    {
        u8 *p = (u8 *)gMenuGraphicsUnitResourceState + 0x90 + i * 0x2f4;
        if (*(void **)(p + 0x2e0) == key) {
            b = p;
            c = p + 0x2a0;
            goto d2;
        }
    }
    i++;
c2:
    if (i < 0x18) goto b2;
    }
d2:
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 10 || ent == 0) return;
    TransferQueue_Push(0x23, ent->f8, b, 0x280);
    TransferQueue_Push(0x1e, ent->fc, c, 0x20);
}
