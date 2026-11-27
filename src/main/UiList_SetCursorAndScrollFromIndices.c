#include "types.h"

typedef struct O {
    u8 pad0[0x9c];
    s16 f9c;
    s16 f9e;
    s16 fa0;
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
} O;

extern u32 UiList_GetVisibleRowCount(O *o);
extern u32 UiList_GetVisibleColumnCount(O *o);

s32 UiList_SetCursorAndScrollFromIndices(O *o, s32 a, s32 b)
{
    s32 v5 = (s16)UiList_GetVisibleRowCount(o);
    s32 v6 = (s16)UiList_GetVisibleColumnCount(o);
    s32 n = o->fa0;
    s32 x;
    s32 y;
    s32 w;
    s16 remY;
    s16 quoY;
    s32 xq;
    s32 s;
    if (n == 0) {
        o->fa6 = 0;
        o->fa4 = 0;
        o->fa8 = 0;
        o->fa2 = 0;
        return 1;
    }
    if (b < a) {
        b = a;
    }
    if (a < 0) {
        x = 0;
    } else {
        x = n - 1;
        if (a <= x) {
            x = a;
        }
    }
    if (b < 0) {
        y = 0;
    } else {
        y = n - 1;
        if (b <= y) {
            y = b;
        }
    }
    if (v5 > o->f9c) {
        v5 = o->f9c;
    }
    if (v6 > o->f9e) {
        v6 = o->f9e;
    }
    o->fa8 = x % o->f9e;
    o->fa6 = x / o->f9e;
    w = o->f9e;
    remY = y % w;
    quoY = y / w;
    xq = o->fa6;
    s = xq + v5;
    if (s > o->f9c) {
        o->fa6 = o->f9c - v5;
        o->fa4 = v5 - 1;
    } else if (quoY <= s - 1) {
        o->fa4 = quoY - xq;
    } else {
        o->fa4 = v5 - 1;
        o->fa6 = quoY - o->fa4;
    }
    xq = o->fa8;
    s = xq + v6;
    if (s > o->f9e) {
        o->fa8 = o->f9e - v6;
        o->fa2 = v6 - 1;
        return 1;
    }
    if (remY > s - 1) {
        o->fa2 = v6 - 1;
        o->fa8 = quoY - o->fa2;
        return 1;
    }
    o->fa2 = remY - xq;
    return 1;
}
