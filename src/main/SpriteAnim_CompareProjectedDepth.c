#include "types.h"

typedef struct { u8 p0[0x14]; s16 f14; u8 p1[2]; s16 f18; u8 p2[0x0a]; s16 f24; } L;
typedef struct { u8 p[0x150]; L *l; } O;

s32 SpriteAnim_CompareProjectedDepth(O **pa, O **pb)
{
    O *a = *pa;
    O *b = *pb;
    s32 d;
    L *lb, *la;
    lb = b->l;
    la = a->l;
    if (la == lb) return 0;
    if (la == 0) return -1;
    if (lb == 0) return 1;
    if (la->f24 < lb->f24) return -1;
    if (la->f24 > lb->f24) return 1;
    d = (la->f14 - lb->f14) + (la->f18 - lb->f18);
    if (d > 0) {
        la->f24 = la->f24 + 1;
        return -1;
    }
    if (d < 0) {
        la->f24 = la->f24 - 1;
        return 1;
    }
    if (a < b) return 1;
    return -(a > b);
}
