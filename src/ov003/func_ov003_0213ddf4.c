#include "types.h"
typedef struct { u8 pad0[4]; s32 x; s32 y; } P;
typedef struct {
    u8 pad0[0xec]; s32 ox; s32 oy;
    u8 pad1[0x1bc - 0xf4]; P *p;
    u8 pad2[0x8474 - 0x1c0]; s8 sel[0x400];
    u8 pad3[0x8874 - 0x8874]; s32 cnt; s32 cur;
} S;
extern S *gWorldMap;
extern void func_ov003_02137264(s32 a);
extern void func_ov003_02132fc0(u32 a);
void func_ov003_0213ddf4(u32 a, u32 b, u32 c)
{
    if (b & 0x300) {
        if (gWorldMap->cnt == 0) {
            return;
        }
        if (b & 0x100) {
            gWorldMap->cur++;
            if (gWorldMap->cur > gWorldMap->cnt - 1) {
                gWorldMap->cur = 0;
            }
            func_ov003_02137264(gWorldMap->sel[gWorldMap->cur]);
            func_ov003_02132fc0(6);
        } else if (b & 0x200) {
            gWorldMap->cur--;
            if (gWorldMap->cur < 0) {
                gWorldMap->cur = gWorldMap->cnt - 1;
            }
            func_ov003_02137264(gWorldMap->sel[gWorldMap->cur]);
            func_ov003_02132fc0(6);
        }
        return;
    }
    if (c & 2) {
        func_ov003_02137264(gWorldMap->sel[0]);
        func_ov003_02132fc0(6);
        gWorldMap->cur = 0;
        return;
    }
    if (a & 0x40) {
        P *p = gWorldMap->p;
        s32 d = p->y - gWorldMap->oy;
        if (d > 0x8000) {
            p->y -= 0x3000;
        }
    } else if (a & 0x80) {
        P *p = gWorldMap->p;
        s32 d = p->y - gWorldMap->oy;
        if (d < 0xb8000) {
            p->y += 0x3000;
        }
    }
    if (a & 0x10) {
        P *p = gWorldMap->p;
        s32 d = p->x - gWorldMap->ox;
        if (d < 0xf8000) {
            p->x += 0x3000;
        }
    } else if (a & 0x20) {
        P *p = gWorldMap->p;
        s32 d = p->x - gWorldMap->ox;
        if (d > 0x8000) {
            p->x -= 0x3000;
        }
    }
}
