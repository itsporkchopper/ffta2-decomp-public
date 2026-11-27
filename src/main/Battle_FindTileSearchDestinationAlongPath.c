#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u16 h0; u8 b2; u8 b3; } E;
extern E *Battle_GetTileSearchNode(void *, s32, s32);
extern s32 Battle_IsTileSearchDestinationAllowed(void *, s32, s32, u32);
s32 Battle_FindTileSearchDestinationAlongPath(void *s, u8 x, u8 y, u8 *oa, u8 *ob, u16 h)
{
    s32 cx;
    s32 cy;
    E *e;
    s32 sy = y;
    cx = x;
    cy = y;
    if (Battle_IsTileSearchDestinationAllowed(s, x, y, 0xff) == 0) return 0;
    for (;;) {
        e = Battle_GetTileSearchNode(s, cx, cy);
        if (Battle_IsTileSearchDestinationAllowed(s, cx, cy, h) != 0) {
            *oa = cx;
            *ob = cy;
            break;
        }
        if (e->h0 == 0) {
            *oa = x;
            *ob = sy;
            break;
        }
        cx = e->b2;
        cy = e->b3;
    }
    return 1;
}
