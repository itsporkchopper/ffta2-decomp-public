#pragma opt_lifetimes off
#include "types.h"

extern const s32 data_0211968c[];
extern const s32 data_0211964c[];

void func_02020080(u8 *src, s16 *dst, s32 n, s32 *st)
{
    s32 step;
    s32 pred;
    s32 idx;
    u32 cur;
    s32 nib;
    const s32 *ptab;
    s32 toggle;
    s32 diff;
    pred = st[0];
    idx = st[1];
    toggle = 0;
    cur = 0;
    ptab = data_0211964c;
    step = data_0211968c[idx];
    goto cond;
body:
    if (toggle != 0) {
        nib = cur;
    } else {
        cur = *src++;
        nib = cur >> 4;
        cur &= 0xf;
    }
    n--;
    toggle = toggle == 0;
    idx += ptab[nib];
    if (idx < 0) {
        idx = 0;
    }
    if (idx > 0x58) {
        idx = 0x58;
    }
    diff = step >> 3;
    if (nib & 4) {
        diff += step;
    }
    if (nib & 2) {
        diff += step >> 1;
    }
    if (nib & 1) {
        diff += step >> 2;
    }
    if (nib & 8) {
        pred -= diff;
    } else {
        pred += diff;
    }
    if (pred < -0x800000) {
        pred = -0x800000;
    }
    if (pred > 0x7fff00) {
        pred = 0x7fff00;
    }
    step = data_0211968c[idx];
    *dst++ = (pred + 0x80) / 256;
cond:
    if (n > 0) goto body;
    st[0] = pred;
    st[1] = idx;
}
