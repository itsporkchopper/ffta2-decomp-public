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
extern St *gWorldMap;
extern u32 WorldMap_TestAreaRouteNodeFlag(s32 x);
extern BOOL WorldMap_IsCursorCycleNodeKind(s32 x);
extern void WorldMap_ClampAreaCursor(s32 *o);

#define G gWorldMap

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_dead_assignments off
s32 WorldMap_UpdateAreaCursor(u16 keys, u16 keys2, u16 *flag, s32 off, s32 *out, s32 val) {
    s32 fl;
    s32 i;
    s32 idx;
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
    if (WorldMap_TestAreaRouteNodeFlag((s32)((u32)off + (u32)i)) != 0) {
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
        fl = 0;
        if ((*flag & 2) != 0) {
            fl = 1;
            G->cur = val;
            *(volatile u16 *)flag = 0;
            goto done;
        } else if ((keys2 & 0x100) != 0) {
            idx = G->cur;
            for (;;) {
                idx++;
                if (idx >= G->n) idx = 0;
                if (G->cur == idx) break;
                if (WorldMap_IsCursorCycleNodeKind(G->items[idx].f14) != 0 && WorldMap_TestAreaRouteNodeFlag((s32)((u32)off + (u32)idx)) != 0) {
                    fl = 1;
                    break;
                }
            }
            G->cur = idx;
        } else if ((keys2 & 0x200) != 0) {
            idx = G->cur;
            for (;;) {
                idx--;
                if (idx < 0) idx = (s16)((u32)G->n - 1u);
                if (G->cur == idx) break;
                if (WorldMap_IsCursorCycleNodeKind(G->items[idx].f14) != 0 && WorldMap_TestAreaRouteNodeFlag((s32)((u32)off + (u32)idx)) != 0) {
                    fl = 1;
                    break;
                }
            }
            G->cur = idx;
        } else {
            goto done;
        }
        i = idx;
    done:
        if (fl == 0) return -1;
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
        fl = 0;
        if ((keys & 0x40) != 0) {
            fl = 1;
            o[2] = (s32)((u32)o[2] - 0x3000u);
        } else if ((keys & 0x80) != 0) {
            o[2] = (s32)((u32)o[2] + 0x3000u);
            fl = 1;
        }
        if ((keys & 0x10) != 0) {
            fl = 1;
            o[1] = (s32)((u32)o[1] + 0x3000u);
        } else if ((keys & 0x20) != 0) {
            fl = 1;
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
                if (fl == 0) {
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
        WorldMap_ClampAreaCursor(o);
        reached = 0;
        if (best != -1) {
            if (G->items[best].x == o[1] / 4096 && G->items[best].y == o[2] / 4096) reached = 1;
        }
        *out = reached;
        if ((keys & 0xf0) == 0 && reached != 0) return 1;
        return -1;
    }
}
