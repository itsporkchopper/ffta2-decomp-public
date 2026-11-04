#include "types.h"
typedef struct { u8 pad0[1]; u8 start; u8 end; u8 pad3[2]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 pad6[2]; } A;
typedef struct { u8 pad0[3]; u8 id; u8 pad4[0x18 - 4]; } B;
typedef struct {
    u8 pad0[0x100]; s16 cur_id;
    u8 pad1[0x13c - 0x102]; A *a; B *b;
    u8 pad2[0x8474 - 0x144]; s8 sel[0x400];
    s32 cnt; s32 cur;
} S;
extern S *data_ov003_0213f0a0;
extern s8 data_ov003_0213ee2c[];
extern s32 func_020d0c50(u32 a);
extern s32 func_ov003_0213c418(s32 a, s32 b);
extern s32 func_ov003_0213c4d0(s32 a);
extern s32 func_ov003_0213dfd0(s32 a);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void func_ov003_0213e018(void)
{
    A *e2;
    A *e;
    s32 id2;
    s32 i;
    s32 id1;
    s32 sel;
    s32 mode;
    s32 k;
    mode = 0;
    sel = func_020d0c50(0x16);
    data_ov003_0213f0a0->sel[0] = sel;
    data_ov003_0213f0a0->cnt = 1;
    data_ov003_0213f0a0->cur = 0;
    e = &data_ov003_0213f0a0->a[sel];
    if (e->b0) {
        mode = 0;
    }
    if (e->b1) {
        mode = 1;
    }
    if (e->b2) {
        mode = 2;
    }
    i = e->start;
    goto c1;
b1:
    {
        id1 = data_ov003_0213f0a0->b[i].id;
        if (id1 != 0) {
            if (func_ov003_0213c418(data_ov003_0213ee2c[sel], data_ov003_0213ee2c[id1]) == 1) {
                if (func_ov003_0213c4d0(data_ov003_0213ee2c[id1]) != 0) {
                    data_ov003_0213f0a0->sel[data_ov003_0213f0a0->cnt] = id1;
                    data_ov003_0213f0a0->cnt++;
                }
            }
        }
    }
    i++;
c1:
    if (i <= e->end) goto b1;
    i = 1;
    goto c2;
b2:
    {
        e2 = &data_ov003_0213f0a0->a[i];
        if (i == sel) {
            goto n2;
        }
        if (mode == 0 && !e2->b0) {
            goto n2;
        }
        if (mode == 1 && !e2->b1) {
            goto n2;
        }
        if (mode == 2 && !e2->b2) {
            goto n2;
        }
        k = e2->start;
        goto c3;
b3:
        {
            id2 = data_ov003_0213f0a0->b[k].id;
            if (id2 != 0) {
                if (func_ov003_0213c418(data_ov003_0213ee2c[i], data_ov003_0213ee2c[id2]) == 1) {
                    if (func_ov003_0213c4d0(data_ov003_0213ee2c[id2]) != 0) {
                        if (func_ov003_0213dfd0(id2) != 0) {
                            data_ov003_0213f0a0->sel[data_ov003_0213f0a0->cnt] = id2;
                            data_ov003_0213f0a0->cnt++;
                        }
                    }
                }
            }
        }
        k++;
c3:
        if (k <= e2->end) goto b3;
    }
n2:
    i++;
c2:
    if (i <= 0x14) goto b2;
    {
        S *s = data_ov003_0213f0a0;
        i = 0;
        goto c4;
b4:
        if (s->cur_id == s->sel[i]) {
            s->cur = i;
            return;
        }
        i++;
c4:
        if (i < s->cnt) goto b4;
    }
}
