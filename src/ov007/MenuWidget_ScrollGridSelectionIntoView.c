#include "types.h"

extern void MenuWidget_GetSelectedIconGridCellCenter(u32 o, s16 *out);
extern void MenuWidget_GetIconGridCellSize(u32 o, s16 *out);
extern s32 FX_Sqrt(s32 v);
extern void LineStepper_Init(u8 *p, s32 a, s32 b, s32 c, s32 d);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MenuWidget_ApplyGridScrollOffset(u8 *p, s32 a, s32 b);

#pragma opt_lifetimes off
u16 MenuWidget_ScrollGridSelectionIntoView(u8 *p, u32 a, u32 b)
{
    s16 pt[2];
    s16 sz[2];
    s16 cx, cy;
    s32 xl, xh, yl, yh;
    s32 nx;
    s32 ny;
    s16 r6 = 0;
    s32 flag;
    u32 len;
    s32 rr;
    MenuWidget_GetSelectedIconGridCellCenter(*(u32 *)(p + 0x720), pt);
    cx = *(s16 *)(p + 0x6d8);
    cy = *(s16 *)(p + 0x6ee);
    xl = 0x2f - cx;
    xh = 0xd1 - cx;
    yl = 0x30 - cy;
    yh = 0x5b - cy;
    nx = -cx;
    flag = 0;
    if (pt[0] < xl) {
        nx = pt[0] - 0x2f;
        if (nx < *(s16 *)(p + 0x6d0)) {
            nx = *(s16 *)(p + 0x6d0);
        }
        flag = 1;
    } else if (pt[0] > xh) {
        nx = pt[0] - 0xd1;
        if (nx > *(s16 *)(p + 0x6d4)) {
            nx = *(s16 *)(p + 0x6d4);
        }
        flag = 1;
    }
    ny = -cy;
    if (pt[1] < yl) {
        ny = pt[1] - 0x30;
        flag = 1;
        if (ny < *(s16 *)(p + 0x6d2)) {
            ny = *(s16 *)(p + 0x6d2);
        }
    } else if (pt[1] > yh) {
        ny = pt[1] - 0x5b;
        flag = 1;
        if (ny > *(s16 *)(p + 0x6d6)) {
            ny = *(s16 *)(p + 0x6d6);
        }
    }
    if (flag != 0) {
        nx = -nx;
        ny = -ny;
        if (a != 0) {
            s32 dx = nx - cx;
            s32 dy;
            if (dx < 0) {
                dx = -dx;
            }
            dy = ny - cy;
            if (dy < 0) {
                dy = -dy;
            }
            len = FX_Sqrt((dx * dx + dy * dy) << 12) / 4096;
            MenuWidget_GetIconGridCellSize(*(u32 *)(p + 0x720), sz);
            rr = FX_Sqrt((sz[0] * (sz[0] * 2)) << 12) / 4096;
            p[0x85] = 0;
            r6 = 4;
            if (len > rr) {
                if (b != 0) {
                    r6 += len / 20;
                    p[0x85] = 6;
                } else {
                    r6 += len / 40;
                }
            }
            if (*(s16 *)(p + 0x6d8) != nx) {
                LineStepper_Init(p + 0x6d8, *(s16 *)(p + 0x6d8), 0, (s16)nx, r6);
            }
            if (*(s16 *)(p + 0x6ee) != ny) {
                LineStepper_Init(p + 0x6ee, *(s16 *)(p + 0x6ee), 0, (s16)ny, r6);
            }
        } else {
            MI_CpuFill8(p + 0x6d8, 0, 0x16);
            MI_CpuFill8(p + 0x6ee, 0, 0x16);
            MenuWidget_ApplyGridScrollOffset(p, (s16)nx, (s16)ny);
            p[0x85] = 0;
        }
    }
    return r6;
}
