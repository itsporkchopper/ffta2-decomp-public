#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#include "types.h"
typedef struct { u8 w, h; u8 pad2[2]; u8 b4, b5, b6, b7; u8 b8, b9; u8 pada[2]; void *fc; } O;
typedef struct { u8 pad[8]; u8 w, h; } I;
extern s32 Map_IsTileDataReady(void);
extern void MI_CpuFill8(void *, s32, s32);
extern BOOL Map_IsTileAllowedForCursorBounds(u32, u32);
extern BOOL Map_IsTileAllowedForHighlightBounds(u32, u32);
extern u32 Map_GetTileHeight(u32, u32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
void Map_InitializeTileBoundsAndHighlightGrid(O *o, I *in)
{
    u8 x;
    u8 y;
    u32 minx;
    u32 maxx;
    u32 miny;
    u32 maxy;
    s32 size;
    u32 v;
    void *buf;
    minx = 0x20;
    maxx = 0;
    miny = minx;
    maxy = maxx;
    if (Map_IsTileDataReady() == 0) return;
    MI_CpuFill8(o, 0, 0x10);
    o->w = in->w;
    o->h = in->h;
    o->b8 = minx;
    o->b9 = maxx;
    y = 0;
    goto cy;
by:
    x = 0;
    goto cx;
bx:
    if (Map_IsTileAllowedForCursorBounds(x, y) != 0) {
        if (x < minx) minx = x;
        if (x > maxx) maxx = x;
        if (y < miny) miny = y;
        if (y > maxy) maxy = y;
        if (Map_IsTileAllowedForHighlightBounds(x, y) != 0) {
            v = Map_GetTileHeight(x, y);
            if (v < o->b8) o->b8 = v;
            if (v > o->b9) o->b9 = v;
        }
    }
    x++;
cx:
    if (x < o->w) goto bx;
    y++;
cy:
    if (y < o->h) goto by;
    o->b4 = minx;
    o->b5 = miny;
    o->b6 = maxx - minx + 1;
    o->b7 = maxy - miny + 1;
    size = o->w * o->h;
    buf = Mem_AllocFromHeap(6, size >= 0 ? size : -size, 5, 1);
    MI_CpuFill8(buf, 0, size);
    o->fc = buf;
}
