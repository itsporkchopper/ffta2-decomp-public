#include "types.h"
typedef struct { s16 x, p2, y; } P;
typedef struct {
    u8 c, d, e, f;
    s16 pt[3];
    u8 cell[4];
    s16 q[3];
} L;
extern s32 Map_IsTileDataReady(void);
extern void Map_ProjectWorldPositionVector(void *, void *);
extern void Map_WorldToTilePositionVector(void *, void *);
extern void Map_TileToWorldPositionVector(void *, void *);
extern s32 Map_CalculateFlaggedNeighborDepthOffset(s32, u32, u32, u32, u8 *);

s16 Map_GetWorldPositionDepthOffset(s16 *p)
{
    L l;
    s32 r4;
    s32 r5;
    s32 r6;
    s32 r7;
    s32 r8;
    s32 r9;
    s32 r10;
    s32 d;
    s32 fl1;
    s32 fl2;
    fl1 = 0;
    fl2 = 0;
    r7 = 0; r8 = 0; r9 = 0; r10 = 0;
    if (Map_IsTileDataReady() == 0) return r10;
    Map_ProjectWorldPositionVector(l.q, p);
    Map_WorldToTilePositionVector(l.cell, p);
    Map_TileToWorldPositionVector(l.pt, l.cell);
    r4 = Map_CalculateFlaggedNeighborDepthOffset(l.q[2], l.cell[0], l.cell[2], 3, &l.f);
    switch (l.f) { case 1: fl1 = 1; break; case 2: fl2 = 1; }

    r5 = 0;
    l.e = 0;
    if (p[0] - l.pt[0] > 8) {
        r5 = Map_CalculateFlaggedNeighborDepthOffset(l.q[2], (u8)(l.cell[0] + 1), l.cell[2], 3, &l.e);
        r9 = 1;
    } else if (p[0] - l.pt[0] < r5 - 8) {
        r5 = Map_CalculateFlaggedNeighborDepthOffset(l.q[2], (u8)(l.cell[0] - 1), l.cell[2], 3, &l.e);
        r8 = 1;
    }
    switch (l.e) { case 1: fl1 = 1; break; case 2: fl2 = 1; }

    r6 = 0;
    l.d = 0;
    if (p[2] - l.pt[2] > 8) {
        r6 = Map_CalculateFlaggedNeighborDepthOffset(l.q[2], l.cell[0], (u8)(l.cell[2] + 1), 3, &l.d);
        r7 = 1;
    } else if (p[2] - l.pt[2] < r6 - 8) {
        r6 = Map_CalculateFlaggedNeighborDepthOffset(l.q[2], l.cell[0], (u8)(l.cell[2] - 1), 3, &l.d);
        r10 = 1;
    }
    switch (l.d) { case 1: fl1 = 1; break; case 2: fl2 = 1; }

    d = 0;
    l.c = 0;
    if ((r7 != 0 || r10 != 0) && (r9 != 0 || r8 != 0)) {
        if (r7 != 0 && r8 != 0) {
            d = Map_CalculateFlaggedNeighborDepthOffset(l.q[2], (u8)(l.cell[0] - 1), (u8)(l.cell[2] + 1), 3, &l.c);
        } else if (r8 != 0 && r10 != 0) {
            d = Map_CalculateFlaggedNeighborDepthOffset(l.q[2], (u8)(l.cell[0] - 1), (u8)(l.cell[2] - 1), 3, &l.c);
        } else if (r10 != 0 && r9 != 0) {
            d = Map_CalculateFlaggedNeighborDepthOffset(l.q[2], (u8)(l.cell[0] + 1), (u8)(l.cell[2] - 1), 3, &l.c);
        } else if (r9 != 0 && r7 != 0) {
            d = Map_CalculateFlaggedNeighborDepthOffset(l.q[2], (u8)(l.cell[0] + 1), (u8)(l.cell[2] + 1), 3, &l.c);
        }
        switch (l.c) { case 1: fl1 = 1; break; case 2: fl2 = 1; }
    }
    if (fl1 == 0 && fl2 == 0) return 0;
    if (r4 == 0) {
        if (r5 != 0) r4 = r5;
        else if (r6 != 0) r4 = r6;
        else r4 = d;
    }
    if (fl1 != 0) {
        if (r5 != 0 && r5 < r4) r4 = r5;
        if (r6 != 0 && r6 < r4) r4 = r6;
        if (d != 0 && d < r4) r4 = d;
    } else {
        if (r5 != 0 && r5 > r4) r4 = r5;
        if (r6 != 0 && r6 > r4) r4 = r6;
        if (d != 0 && d > r4) r4 = d;
    }
    return r4;
}
