#include "types.h"
typedef struct { s32 p0; s32 x; s32 y; s32 p3; s32 p4; s32 f14; s32 pad[6]; } It;
typedef struct {
    u8 pad[0x106];
    s16 cur;
    s16 sel;
    s16 pad2;
    s16 hov;
    u8 pad3[0x8360 - 0x10e];
    It *items;
    s32 n;
    u8 pad4[0x8390 - 0x8368 - 4];
    s32 spd;
} St;
extern St *data_ov003_0213f0a0;
extern u32 func_ov003_0213c4e0(s32 x);
extern BOOL func_ov003_0213bdb8(s32 x);
extern void func_ov003_0213bd30(s32 *o);

#define G data_ov003_0213f0a0

#pragma opt_strength_reduction off
#pragma opt_propagation off
s32 func_ov003_0213be28(u16 keys, u16 keys2, u16 *flag, s32 off, s32 *out, s32 val) {
    s32 i;
    s32 bestDist = 0x7fffffff;
    s32 best;
    s32 *o = *(s32 **)((u8 *)G + 0x1bc);
    {
    s32 cx = o[1] / 4096;
    s32 cy = o[2] / 4096;
    best = -1;
    i = 0;
    goto lc;
lb:
    if (func_ov003_0213c4e0((s32)((u32)off + (u32)i)) != 0) {
        It *it = &G->items[i];
        s32 dx = (s32)((u32)cx - (u32)it->x);
        s32 dy = (s32)((u32)cy - (u32)it->y);
        s32 d = dx * dx + dy * dy;
        if (d < bestDist && d < 400) {
            best = i;
            bestDist = d;
        }
    }
    i++;
lc:
    if (i < G->n) goto lb;
    }
    if ((keys2 & 0x300) != 0 || (*flag & 2) != 0) {
        i = 0;
        if ((*flag & 2) != 0) {
            i = 1;
            G->cur = val;
            *(volatile u16 *)flag = 0;
        } else if ((keys2 & 0x100) != 0) {
            s32 idx;
            s32 k;
            St **gq;
            s32 z;
            idx = G->cur;
            gq = &data_ov003_0213f0a0;
            k = 0x30;
            z = 0;
            for (;;) {
                idx++;
                if (idx >= (*gq)->n) idx = z;
                if ((*gq)->cur == idx) break;
                if (func_ov003_0213bdb8(((It *)((u8 *)(*gq)->items + idx * k))->f14) != 0 && func_ov003_0213c4e0((s32)((u32)off + (u32)idx)) != 0) {
                    i = 1;
                    break;
                }
            }
            G->cur = idx;
        } else if ((keys2 & 0x200) != 0) {
            s32 idx = G->cur;
            St **gp;
            gp = &data_ov003_0213f0a0;
            for (;;) {
                idx--;
                if (idx < 0) idx = (s16)((u32)(*gp)->n - 1u);
                if ((*gp)->cur == idx) break;
                if (func_ov003_0213bdb8((*gp)->items[idx].f14) != 0 && func_ov003_0213c4e0((s32)((u32)off + (u32)idx)) != 0) {
                    i = 1;
                    break;
                }
            }
            G->cur = idx;
        }
        if (i == 0) return -1;
        if ((keys & 0xf0) != 0) *out = 1;
        {
            s32 c = G->cur;
            o[1] = (s32)((u32)G->items[c].x << 12);
            o[2] = (s32)((u32)G->items[c].y << 12);
            G->hov = c;
            G->sel = c;
        }
        return 1;
    } else {
        s32 reached;
        i = 0;
        if ((keys & 0x40) != 0) {
            i = 1;
            o[2] = (s32)((u32)o[2] - 0x3000u);
        } else if ((keys & 0x80) != 0) {
            o[2] = (s32)((u32)o[2] + 0x3000u);
            i = 1;
        }
        if ((keys & 0x10) != 0) {
            i = 1;
            o[1] = (s32)((u32)o[1] + 0x3000u);
        } else if ((keys & 0x20) != 0) {
            i = 1;
            o[1] = (s32)((u32)o[1] - 0x3000u);
        }
        if (best != -1) {
            if (bestDist < 100) G->sel = best;
        } else {
            G->sel = best;
        }
        if (best == -1) {
            G->spd = 0;
            G->hov = -1;
        } else {
            if (G->hov != best) {
            if (bestDist <= 4) {
                It *it = &G->items[best];
                s32 snapx = it->x << 12;
                s32 snapy = it->y;
                o[1] = snapx;
                o[2] = snapy << 12;
                G->spd = 0;
                G->cur = best;
                G->hov = best;
            } else if (bestDist < 400) {
                It *it = &G->items[best];
                s32 tx = it->x;
                s32 txf = (s32)((u32)tx << 12);
                s32 ty = it->y;
                s32 dxf = (s32)(((u32)(s32)((u32)tx << 12)) - (u32)o[1]);
                s32 dyf = ((s32)((u32)ty << 12)) - o[2];
                s32 ddx = dxf / 4096;
                if (ddx == 0) {
                    o[1] = txf;
                } else {
                    o[1] += dxf * G->spd / 4096;
                    if (dxf < 0) {
                        if (o[1] <= txf) o[1] = txf;
                    } else {
                        if (o[1] >= txf) o[1] = txf;
                    }
                }
                if (dyf / 4096 == 0) {
                    o[2] = ((s32)((u32)ty << 12));
                } else {
                    s32 oy = o[2];
                    o[2] = (s32)((u32)oy + (u32)((s32)((u32)dyf * (u32)G->spd) / 4096));
                    if (dyf < 0) {
                        if (o[2] <= ((s32)((u32)ty << 12))) o[2] = ((s32)((u32)ty << 12));
                    } else {
                        if (o[2] >= ((s32)((u32)ty << 12))) o[2] = ((s32)((u32)ty << 12));
                    }
                }
                if (i == 0) {
                    G->spd = (s32)((u32)G->spd + 0x88u);
                } else {
                    G->spd = (s32)((u32)G->spd - 0x88u);
                    if (G->spd < 0) G->spd = 0;
                }
            } else {
                G->hov = -1;
            }
            } else {
                if (bestDist < 400 && (keys & 0xf0) == 0) G->hov = -1;
            }
        }
        func_ov003_0213bd30(o);
        reached = 0;
        if (best != -1) {
            if (G->items[best].x == o[1] / 4096 && G->items[best].y == o[2] / 4096) reached = 1;
        }
        *out = reached;
        if ((keys & 0xf0) == 0 && reached != 0) return 1;
        return -1;
    }
}
