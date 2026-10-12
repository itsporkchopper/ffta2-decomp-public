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
extern const s8 data_ov003_0213ee2c[];
extern s32 func_020d0c50(u32 a);
extern s32 func_ov003_0213c418(s32 a, s32 b);
extern s32 func_ov003_0213c4d0(s32 a);
extern s32 func_ov003_0213dfd0(s32 a);
void func_ov003_0213e018(void)
{
    s32 mode = 0;
    s32 sel;
    s32 i;
    s32 j;
    A *e;
    sel = func_020d0c50(0x16);
    data_ov003_0213f0a0->sel[0] = sel;
    data_ov003_0213f0a0->cnt = 1;
    data_ov003_0213f0a0->cur = 0;
    e = &data_ov003_0213f0a0->a[sel];
    i = e->start;
    if (e->b0) {
    }
    if (e->b1) {
        mode = 1;
    }
    if (e->b2) {
        mode = 2;
    }
    for (; i <= e->end; i++) {
        s32 id = data_ov003_0213f0a0->b[i].id;
        if (id != 0) {
            if (func_ov003_0213c418(data_ov003_0213ee2c[sel], data_ov003_0213ee2c[id]) == 1) {
                if (func_ov003_0213c4d0(data_ov003_0213ee2c[id]) != 0) {
                    data_ov003_0213f0a0->sel[data_ov003_0213f0a0->cnt] = id;
                    data_ov003_0213f0a0->cnt++;
                }
            }
        }
    }
    for (j = 1; j <= 0x14; j++) {
        s32 k;
        e = &data_ov003_0213f0a0->a[j];
        if (j == sel) {
            continue;
        }
        if (mode == 0 && !e->b0) {
            continue;
        }
        if (mode == 1 && !e->b1) {
            continue;
        }
        if (mode == 2 && !e->b2) {
            continue;
        }
        for (k = e->start; k <= e->end; k++) {
            s32 id = data_ov003_0213f0a0->b[k].id;
            if (id != 0) {
                if (func_ov003_0213c418(data_ov003_0213ee2c[j], data_ov003_0213ee2c[id]) == 1) {
                    if (func_ov003_0213c4d0(data_ov003_0213ee2c[id]) != 0) {
                        if (func_ov003_0213dfd0(id) != 0) {
                            data_ov003_0213f0a0->sel[data_ov003_0213f0a0->cnt] = id;
                            data_ov003_0213f0a0->cnt++;
                        }
                    }
                }
            }
        }
    }
    {
        S *s = data_ov003_0213f0a0;
        for (i = 0; i < s->cnt; i++) {
            if (s->cur_id == s->sel[i]) {
                s->cur = i;
                return;
            }
        }
    }
}
