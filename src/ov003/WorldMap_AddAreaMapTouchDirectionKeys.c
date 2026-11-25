#include "types.h"
typedef struct { u8 pad0[4]; s32 x; s32 y; } P;
typedef struct {
    u8 pad0[0x118]; s32 px; s32 py;
    u8 pad1[0x1bc - 0x120]; P *p;
} S;
extern S *gWorldMap;
extern s32 Touch_GetPos(u8 *x, u8 *y);
extern s32 HitRects_HasOtherHitAt(u32 a, u32 x, u32 y);
u16 WorldMap_AddAreaMapTouchDirectionKeys(u16 flags)
{
    u8 x;
    u8 y;
    P *p = gWorldMap->p;
    if (Touch_GetPos(&x, &y) != 0) {
        if (HitRects_HasOtherHitAt(0, x, y) == 0) {
            s32 ax = p->x + gWorldMap->px;
            s32 ay = p->y + gWorldMap->py;
            s32 cx = ax / 4096;
            s32 cy = ay / 4096;
            s32 xx = x;
            s32 yy;
            s32 l = cx - 8;
            s32 t = cy - 8;
            s32 h = l + 16;
            s32 v = t + 16;
            s32 in;
            yy = y;
            if (xx < l || xx > h) {
                in = 0;
            } else if (yy < t || yy > v) {
                in = 0;
            } else {
                in = 1;
            }
            if (!in) {
                if (xx > cx) {
                    flags |= 0x10;
                } else if (xx < cx) {
                    flags |= 0x20;
                }
                if (yy > cy) {
                    flags |= 0x80;
                } else if (yy < cy) {
                    flags |= 0x40;
                }
            }
        }
    }
    return flags;
}
