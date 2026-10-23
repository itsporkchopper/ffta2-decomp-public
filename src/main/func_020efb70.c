#include "types.h"
typedef struct { u32 f0; u16 h4, h6; u8 b8, b9, b10, b11; } R;
typedef struct { u8 p[0x44]; u16 h44[5]; } G;
extern u32 func_020b4e18(G *, u32);
extern s32 func_020efde8(G *, u32, u32, R *);
u32 func_020efb70(G *g, u32 idx)
{
    R buf[3];
    u32 f = 0;
    s32 n;
    s32 k;
    s32 j;
    u32 v;
    if (g == 0) return 0;
    if (idx >= 5) return 0;
    v = g->h44[idx];
    if (v < 1 || v > 0x19b) return 0;
    n = func_020efde8(g, v, 3, buf);
    for (j = 0; j < n; j++) {
        u32 h;
        if (buf[j].b8 == 0) continue;
        h = buf[j].h4;
        if (h >= 1 && h <= 0x335) continue;
        if (buf[j].b11 & 0x80) continue;
        if (h >= 0x336 && h <= 0x352) {
            if (h == (u16)func_020b4e18(g, 0x28)) f |= 1;
        } else if (h >= 0x353 && h <= 0x37a) {
            if (h == (u16)func_020b4e18(g, 0x29)) f |= 2;
        }
    }
    for (j = 0; j < 5; j++) {
        if (j == idx) continue;
        v = g->h44[j];
        if (v < 1 || v > 0x19b) continue;
        n = func_020efde8(g, v, 3, buf);
        for (k = 0; k < n; k++) {
            u32 h;
            if (buf[k].b8 == 0) continue;
            h = buf[k].h4;
            if (h >= 1 && h <= 0x335) continue;
            if (h >= 0x336 && h <= 0x352) {
                if (h == (u16)func_020b4e18(g, 0x28)) f &= ~1;
            } else if (h >= 0x353 && h <= 0x37a) {
                if (h == (u16)func_020b4e18(g, 0x29)) f &= ~2;
            }
        }
    }
    return f;
}
