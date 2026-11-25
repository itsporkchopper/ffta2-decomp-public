#include "types.h"
typedef struct { u8 pad0[4]; s32 x; s32 y; } P;
typedef struct {
    u8 pad0[0xec]; s32 ox; s32 oy;
    u8 pad1[0x1bc - 0xf4]; P *p;
} S;
extern S *gWorldMap;
extern s32 Touch_GetPos(u8 *x, u8 *y);
extern s32 HitRects_HasOtherHitAt(u32 a, u32 x, u32 y);
u16 WorldMap_AddTouchDirectionKeys(u16 flags)
{
    u8 x;
    u8 y;
    if (Touch_GetPos(&x, &y) != 0) {
        if (HitRects_HasOtherHitAt(0, x, y) == 0) {
            s32 xx = x;
            S *s = gWorldMap;
            s32 yy = y;
            s32 dx = s->p->x - s->ox;
            s32 dy = s->p->y - s->oy;
            s32 cx = dx / 4096;
            s32 cy = dy / 4096;
            s32 l = cx - 8;
            s32 t = cy - 8;
            s32 h = l + 16;
            s32 v = t + 16;
            s32 in;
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
