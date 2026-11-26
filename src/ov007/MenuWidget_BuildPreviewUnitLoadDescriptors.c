#include "types.h"

typedef struct {
    u8 pad[5];
    u8 b5;
    u8 pad2[2];
    u32 w8;
    u8 pad3[0x14];
} E;
typedef struct {
    u32 w0;
    u16 h4;
    u8 b6;
    u8 lo : 4;
    u8 hi : 4;
} O;
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad[2];
    O *p;
} Q;

extern u32 MenuWidget_CollectEntryPreviews(u32 a, E *buf, u32 n);
extern u32 func_ov007_02135874(u32 v);

#pragma opt_strength_reduction off
u8 MenuWidget_BuildPreviewUnitLoadDescriptors(u32 a, Q *q, O *o, u32 max)
{
    E buf[4];
    u8 *wp;
    s32 cnt;
    u8 n;
    s32 i;
    cnt = MenuWidget_CollectEntryPreviews(a, buf, 4);
    if (cnt == 0) {
        return 0;
    }
    n = 0;
    i = 0;
    wp = (u8 *)&buf[0].w8;
    goto cond;
body:
    if (*(u32 *)(wp + i * 32) != 0) {
        if (q != 0 && n < max) {
            O *t;
            o[n].w0 = *(u32 *)(wp + i * 32);
            t = &o[n];
            t->h4 = func_ov007_02135874(((u8 *)&buf[0].b5)[i * 32]);
            t->b6 = 4;
            t->lo = 0;
            t->hi = 1;
            q[n].b0 = 0xc;
            q[n].b1 = 0xff;
            q[n].p = t;
        }
        n = n + 1;
    }
    i++;
cond:
    if (i < cnt) goto body;
    return n;
}
#pragma opt_strength_reduction reset
