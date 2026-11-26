#include "types.h"

typedef struct E { u16 id; u8 m; u8 lo : 4; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; } E;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void func_ov007_02140594(u8 *p, u32 id);
extern s32 func_020f5e4c(u32 id);
extern u8 gMenuWidgetGridNeighborFirstDeltaX[];
extern u8 gMenuWidgetGridNeighborOffsetSuffix[];

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
void MenuWidget_BuildEntryGrid(u8 *p)
{
    s32 k;
    s32 i;
    E *e;
    s32 x;
    s32 y;
    E *b0;
    s32 nx;
    s32 ny;
    u8 *b;
    s32 yoff;
    s32 mn, mx, mnIdx, mxIdx;
    s32 idx;
    i = 0;
    b0 = (E *)(p + 0x88);
    goto c1;
b1:
    e = &b0[i];
    k = i << 2;
    MI_CpuFill8(e, 0, 4);
    *(u16 *)((u8 *)b0 + k) = 0xffff;
    e->lo = 0xb;
    i++;
c1:
    if (i < 400) goto b1;
    mn = 0x200;
    mx = -1;
    i = 0;
    goto c2;
b2:
    func_ov007_02140594(p, (u16)i);
    i++;
c2:
    if (i < 0x200) goto b2;
    y = 0;
    goto c3;
b3:
    yoff = y * 20;
    b = p + 0x88;
    x = 0;
    goto c4;
b4:
    b = p + 0x88;
    idx = x + yoff;
    e = (E *)(b + idx * 4);
    if (*(u16 *)(b + idx * 4) == 0xffff) {
        goto n4;
    }
    if (e->b5 == 0) {
        i = 0;
        goto c5;
b5:
        if (e->m & (1 << i)) {
            nx = x + *(s16 *)(gMenuWidgetGridNeighborFirstDeltaX + i * 4);
            ny = y + *(s16 *)(gMenuWidgetGridNeighborOffsetSuffix + i * 4);
            if (nx < 0 || nx >= 20) {
                e->m &= ~(1 << i);
            } else if (ny < 0 || ny >= 20) {
                e->m &= ~(1 << i);
            } else if (((E *)(p + 0x88 + (ny * 20 + nx) * 4))->b5 == 0) {
                e->m &= ~(1 << i);
            }
        }
        i++;
c5:
        if (i < 8) goto b5;
    }
    if (e->b4) {
        s32 v = func_020f5e4c(e->id);
        if (v < mn) {
            mn = v;
            mnIdx = idx;
        }
        if (v > mx) {
            mx = v;
            mxIdx = idx;
        }
    } else {
        e->id = 0xffff;
        e->lo = 0xb;
    }
n4:
    x++;
c4:
    if (x < 20) goto b4;
    y++;
c3:
    if (y < 20) goto b3;
    *(u16 *)(p + 0x6c8) = mnIdx;
    *(u16 *)(p + 0x6ca) = mxIdx;
}
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
