#include "types.h"

typedef struct {
    u8 pad[0x19e];
    u8 f19e;
    u8 pad1[0x1b0 - 0x19f];
    u8 e[8];
} P;
typedef struct { u32 a; P *p; } G;
extern G data_ov008_02139b40;
extern u32 Pad_GetPressed(void);
extern void func_020a2ae8(u32 a);

#pragma opt_loop_invariants off
void func_ov008_021360d8(u32 dir, s32 sel)
{
    P *p;
    u8 list[8];
    u32 ok;
    s32 i;
    s32 cur;
    u8 n;
    i = n = cur = 0;
    ok = 1;
    goto cond;
body:
    p = data_ov008_02139b40.p;
    if (p->e[i] == 0) {
        list[n] = i;
        if (i == p->f19e) {
            cur = n;
        }
        n++;
    }
    i++;
cond:
    if (i < 8) goto body;
    if (n <= 1) {
        return;
    }
    if (sel != -1) {
        if (cur == sel) {
            ok = 0;
        } else {
            ((volatile G *)&data_ov008_02139b40)->p->f19e = list[sel];
        }
    } else if (dir != 0) {
        if (cur != 0) {
            ((volatile G *)&data_ov008_02139b40)->p->f19e = list[cur - 1];
        } else if ((Pad_GetPressed() & 0x20) == 0) {
            ok = 0;
        } else {
            ((volatile G *)&data_ov008_02139b40)->p->f19e = list[n - 1];
        }
    } else {
        if (cur < n - 1) {
            ((volatile G *)&data_ov008_02139b40)->p->f19e = list[cur + 1];
        } else if ((Pad_GetPressed() & 0x10) == 0) {
            ok = 0;
        } else {
            ((volatile G *)&data_ov008_02139b40)->p->f19e = list[0];
        }
    }
    if (ok != 0) {
        func_020a2ae8(8);
    }
}
