#include "types.h"
typedef struct { u8 valid; u8 pad[3]; u32 flags; u32 w8; } B;
typedef struct { u8 x, y, px, py; s16 cost; u16 h6; } E;
typedef struct { s32 tail; E q[256]; } T;
typedef struct { s16 h0; u8 b2, b3; u16 h4; } N;
typedef struct { s16 x, y; } D;
typedef struct { u8 pad[0x10]; u8 w; u8 h; u8 sx; u8 sy; u8 mode; u8 b15; u8 pad2[2]; u32 f18; } O;
extern const D gBattleTileSearchNeighborOffsets[];
extern N *Battle_GetTileSearchNode();
extern void MI_CpuFill8();
extern s32 abs();
extern s32 Map_GetTileInfo(void *, u8, u8);
extern s32 Unit_FindAtTile(u8, u8);
extern s32 Map_GetTileHeightForMovementProfile();
extern s32 Battle_CanTraverseTileSearchStep();
extern E *Battle_FindQueuedTileSearchNode();
extern s32 Battle_ShouldReplaceTileSearchPath();
#pragma opt_strength_reduction off
static inline BOOL isb2(u8 v) { return v == 2; }
#pragma opt_propagation off
void Battle_BuildTileSearchCostGrid(O *o)
{
    T t;
    B b2;
    B b1;
    N cp;
    s32 v28, v24, v20;
    s32 flag;
    s32 head;
    s32 q;
    s32 i;
    s32 cost;
    u32 d;
    E *r;
    E *e;
    E *e0;
    N *n0;
    s32 adx;
    s32 nx, ny;
    N *n;
    t.tail = 0;
    MI_CpuFill8(t.q, 0xff, 0x800);
    i = t.tail++;
    e0 = &t.q[i];
    t.q[i].x = o->sx;
    e0->y = o->sy;
    e0->px = o->sx;
    e0->py = o->sy;
    e0->cost = 0;
    e0->h6 = 0;
    n0 = Battle_GetTileSearchNode(o, t.q[i].x, e0->y);
    head = 0;
    n0->h0 = 0;
    n0->b2 = o->sx;
    n0->b3 = o->sy;
    n0->h4 = head;
top:
    if (o->f18 & 1) return;
    e = &t.q[head];
    if (e->cost == -1) return;
    head++;
    if (head >= 0x100) head = 0;
    d = 0;
    goto cond;
body:
    nx = e->x + gBattleTileSearchNeighborOffsets[d].x;
    ny = e->y + gBattleTileSearchNeighborOffsets[d].y;
    n = (N *)abs(gBattleTileSearchNeighborOffsets[d].y);
    adx = abs(gBattleTileSearchNeighborOffsets[d].x);
    r = (E *)(adx + (s32)n);
    if (o->mode != 2 && o->mode != 3) goto okm;
    if (adx > 1 || (s32)n > 1) goto next;
okm:
    if (nx < 0 || ny < 0 || !(nx < o->w && ny < o->h)) goto next;
    if (nx == e->px && ny == e->py) goto next;
    n = Battle_GetTileSearchNode(o, nx, ny);
    if (Map_GetTileInfo(&b2, nx, ny) == 0 || b2.valid == 0) goto next;
    q = Unit_FindAtTile(nx, ny);
    flag = 0;
    if (q != 0) flag = 1;
    Map_GetTileInfo(&b1, e->x, e->y);
    if (Battle_CanTraverseTileSearchStep(&b2, &b1, e->x, e->y, nx, ny, (u8 *)o + 0x14, o->f18) == 0) goto next;
    cost = e->cost + (s32)r;
    if (!(b2.flags & 2)) goto acc;
    if (o->b15 == 4 || o->b15 == 3) goto acc;
    if (isb2(o->b15)) goto acc;
    if (o->mode != 3) goto next;
acc:
    r = Battle_FindQueuedTileSearchNode(&t, head, nx, ny);
    if (r != 0) {
        cp.b2 = r->px;
        cp.b3 = r->py;
        cp.h4 = r->h6;
        cp.h0 = r->cost;
        v20 = Map_GetTileHeightForMovementProfile((u8 *)o + 0x14, &b2);
        if (Battle_ShouldReplaceTileSearchPath(&cp, e, flag, nx, ny, cost, &gBattleTileSearchNeighborOffsets[d], v20, Map_GetTileHeightForMovementProfile((u8 *)o + 0x14, &b1)) == 0) goto next;
    }
    v24 = Map_GetTileHeightForMovementProfile((u8 *)o + 0x14, &b2);
    if (Battle_ShouldReplaceTileSearchPath(n, e, flag, nx, ny, cost, &gBattleTileSearchNeighborOffsets[d], v24, Map_GetTileHeightForMovementProfile((u8 *)o + 0x14, &b1)) == 0) goto next;
    n->b2 = e->x;
    n->b3 = e->y;
    n->h0 = cost;
    v28 = Map_GetTileHeightForMovementProfile((u8 *)o + 0x14, &b2);
    n->h4 = e->h6 + abs(v28 - Map_GetTileHeightForMovementProfile((u8 *)o + 0x14, &b1));
    if (flag != 0) n->h4 += 0x40;
    if (t.tail >= 0x100) t.tail = 0;
    if (r == 0) r = &t.q[t.tail++];
    r->cost = cost;
    r->x = nx;
    r->y = ny;
    r->px = e->x;
    r->py = e->y;
    r->h6 = n->h4;
next:
    d++;
cond:
    if (d < 8) goto body;
    e->cost = -1;
    goto top;
}
