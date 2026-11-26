#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"

typedef struct { u8 type; u8 b1; u16 cnt; u16 f4; u16 f6; u8 *ptr; } E;
typedef struct { u8 n; u8 pad; u16 buf[0x201]; E e[3]; } G;

extern void func_ov007_02137fc4(void *p, u16 *a);
extern void func_020b1834(void *p);
extern u8 gMenuWidgetListPresetVisibleRowCountBase[];

void MenuWidget_RefreshListSelectionRecords(u8 *p)
{
    u16 b[3];
    u16 a[3];
    s32 i;
    s32 d;
    s32 row;
    E *e;
    G *g;
    G *post_g;
    switch (p[0x84]) {
    case 0:
    case 4:
    case 5:
        i = 0;
        goto c1;
b1:
        e = &g->e[i];
        {
            u16 index = e->f6;
            u8 *payload = e->ptr;
            u16 old_b = e->b1;
            u16 old_a = payload[index];
            b[i] = old_b;
            a[i] = old_a;
        }
        i++;
c1:
        g = *(G **)(p + 0xa8);
        if (i < g->n) goto b1;
        break;
    case 1:
    case 2:
        i = 0;
        goto c2;
b2:
        e = &g->e[i];
        {
            u16 index = e->f6;
            u16 *payload = (u16 *)e->ptr;
            u16 old_b = e->b1;
            u16 old_a = payload[index];
            b[i] = old_b;
            a[i] = old_a;
        }
        i++;
c2:
        g = *(G **)(p + 0xa8);
        if (i < g->n) goto b2;
        break;
    }
    func_ov007_02137fc4(p, a);
    i = 0;
    goto c3;
b3:
    e = &post_g->e[i];
    d = e->f6 - b[i];
    row = gMenuWidgetListPresetVisibleRowCountBase[p[0x84] * 10];
    if (d < 0 || e->cnt <= row) {
        e->f4 = 0;
    } else if (d + row >= e->cnt) {
        e->f4 = e->cnt - row;
    } else {
        e->f4 = d;
    }
    e->b1 = e->f6 - e->f4;
    i++;
c3:
    post_g = *(G **)(p + 0xa8);
    if (i < post_g->n) goto b3;
    {
        u8 *t = *(u8 **)(p + 0xb4);
        if (t != 0) {
            u8 *t2 = *(u8 **)(t + 0x1d8);
            if (t2 != 0) {
                u8 *t3 = *(u8 **)(t2 + 0x7c);
                if (t3 != 0) {
                    func_020b1834(t3 + 0x24);
                }
            }
        }
    }
}
