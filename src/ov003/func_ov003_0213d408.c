#include "types.h"
typedef struct { u8 pad0[4]; s32 x; s32 y; } P;
typedef struct {
    u8 pad0[0x118]; s32 px; s32 py;
    u8 pad1[0x1bc - 0x120]; P *p;
} S;
extern S *data_ov003_0213f0a0;
extern s32 func_020ca3f8(u8 *x, u8 *y);
extern s32 func_020ca90c(u32 a, u32 x, u32 y);
u16 func_ov003_0213d408(u16 flags)
{
    u8 x;
    u8 y;
    P *p = data_ov003_0213f0a0->p;
    if (func_020ca3f8(&x, &y) != 0) {
        if (func_020ca90c(0, x, y) == 0) {
            s32 ax = p->x + data_ov003_0213f0a0->px;
            s32 ay = p->y + data_ov003_0213f0a0->py;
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
