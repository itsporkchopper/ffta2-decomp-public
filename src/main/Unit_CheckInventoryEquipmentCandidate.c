#include "types.h"
typedef struct { u8 p[0x44]; u16 h44[5]; } G;
typedef struct { u16 h0; s8 b2, b3; } R;
extern u32 Unit_CheckEquipment(G *, u16 *, u32, u32);
u32 Unit_CheckInventoryEquipmentCandidate(G *g, R *r, u16 *buf, u32 d)
{
    u32 n = 0;
    u32 mask = 0;
    u32 f = 0x400;
    s32 i;
    if (r == 0) return 1;
    if (r->h0 >= 1 && r->h0 <= 0x19b) {
        buf[d] = r->h0;
        f = Unit_CheckEquipment(g, buf, 0, d);
        if (r->b2 >= r->b3) f |= 0x20;
        i = 0;
        goto cond;
body:
        if (((volatile R *)r)->h0 == g->h44[i]) {
            mask |= 1 << i;
            f |= 0x10;
            n++;
        }
        i++;
cond:
        if (i < 5) goto body;
        if (n == 1) {
            if ((1 << d) != mask) f |= 0x40;
        }
    }
    return f;
}
