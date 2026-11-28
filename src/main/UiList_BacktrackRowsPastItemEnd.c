#include "types.h"

typedef struct O {
    u8 pad0[0x9e];
    s16 f9e;
    s16 fa0;
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
} O;

s32 UiList_BacktrackRowsPastItemEnd(O *o, s32 r)
{
    s32 n;
    s32 lim;
    s32 t;
    goto cond;
body:
    if (o->fa4 > 0) {
        o->fa4--;
    } else {
        if (o->fa6 <= 0) {
            goto done;
        }
        o->fa6--;
    }
next:
    r = 1;
cond:
    if (o == 0) {
        n = 0;
    } else {
        n = o->fa8 + o->fa2 + o->f9e * (o->fa6 + o->fa4);
    }
    if (o != 0) {
        lim = o->fa0;
    } else {
        lim = 0;
    }
    if (n > lim - 1) goto body;
done:
    return r;
}
