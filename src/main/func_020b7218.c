#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off

typedef struct {
    u16 h0;
    u16 h2;
    u8 b4 : 8;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
    u8 f4 : 1;
    u8 pad5 : 3;
    u8 pad6[2];
} E;

typedef struct {
    u32 a;
    u32 b;
} W;

extern u32 Unit_GetProperty(void *w, s32 k);
extern s32 Unit_TestFlagSafe(void *w, u32 v);
extern s32 func_020b5254(void *w);
extern u32 BattleSlot_GetProperty(u32 a, s32 k);

u32 func_020b7218(s32 n, E *buf, E *out, void *w, u16 sel, void *unused)
{
    u32 a;
    s32 b;
    s32 flag;
    u32 i;
    u32 cnt;
    a = Unit_GetProperty(w, 1);
    b = Unit_TestFlagSafe(w, 0x1c);
    flag = 0;
    cnt = 0;

    if (func_020b5254(w) != 0) {
        sel = Unit_GetProperty(w, 0x1d);
        flag = 1;
    }
    i = 0;
    goto cond;
body:
    if (flag != 0) {
        if (buf->f4) goto next;
        if (buf->f0 && sel <= buf->b4) goto next;
    } else {
        if (buf->f4) goto next;
        if (buf->f0 && sel < buf->b4) goto next;
    }
    if (!buf->f1 && b != 0) goto next;
    if (buf->f3) {
        if (BattleSlot_GetProperty(a, 0x38) & (1 << (buf->h0 - 0x289))) goto next;
    }
    *(W *)&out[cnt] = *(W *)buf;
    cnt = (u16)(cnt + 1);
next:
    i = (u16)(i + 1);
    buf++;
cond:
    if ((s32)i < n) goto body;
    return cnt;
}
