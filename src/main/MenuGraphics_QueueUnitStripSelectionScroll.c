#include "types.h"
typedef struct { u8 b0; u8 pad[3]; s32 f4; s32 ids[9]; u8 b2c; u8 b2d; u8 pad2[2]; } Ent;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern Ent gMenuGraphicsFirstQueuedUnitStripShiftActive[];
typedef struct { u8 pad[0x6c0]; u8 f6c0; u8 pad2[0x15]; u8 f6d6; u8 pad3[0x95]; u8 f76c; u8 pad4[0xf7]; u32 f864; } G5;
extern G5 data_02130510;
extern s32 data_02130c04[];
extern void MenuGraphics_ClearUnitStripScrollRequests(s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
extern void MenuGraphics_ResetStatusTextCache(s32);
#pragma opt_lifetimes off
s32 MenuGraphics_QueueUnitStripSelectionScroll(s32 type, u32 count) {
    u8 i;
    u8 j;
    s32 x;
    Ent *e;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 6) {
        return 0;
    }
    MenuGraphics_ClearUnitStripScrollRequests(0);
    i = 0;
    goto cond;
body:
    if (i == 0x18) {
        return i;
    }
    e = &gMenuGraphicsFirstQueuedUnitStripShiftActive[i];
    e->b0 = 1;
    e->f4 = type;
    MI_CpuFill8(e->ids, 0, 0x24);
    if (type == 6) {
        if (data_02130510.f6d6 != 0) {
            j = 0;
            goto c1;
        b1:
            x = i + (data_02130510.f6c0 - 4 + j);
            if (data_02130510.f76c > 6) goto wa;
            if (x < 0 || x >= data_02130510.f76c) goto n1;
            goto st1;
        wa:
            goto wb;
        wc:
            x += data_02130510.f76c;
        wb:
            if (x < 0) goto wc;
            goto we;
        wd:
            x -= data_02130510.f76c;
        we:
            if (x >= data_02130510.f76c) goto wd;
        st1:
            e->ids[j] = data_02130c04[x];
        n1:
            j++;
        c1:
            if (j < 9) goto b1;
        } else {
            Battle_CopyCachedUnitOrder(e->ids, data_02130510.f6c0 - 4 + i, 9);
        }
    } else {
        if (data_02130510.f6d6 != 0) {
            j = 0;
            goto c2;
        b2:
            x = data_02130510.f6c0 - 6 + j;
            x = x - i;
            if (data_02130510.f76c > 6) goto xa;
            if (x < 0 || x >= data_02130510.f76c) goto n2;
            goto st2;
        xa:
            goto xb;
        xc:
            x += data_02130510.f76c;
        xb:
            if (x < 0) goto xc;
            goto xe;
        xd:
            x -= data_02130510.f76c;
        xe:
            if (x >= data_02130510.f76c) goto xd;
        st2:
            e->ids[j] = data_02130c04[x];
        n2:
            j++;
        c2:
            if (j < 9) goto b2;
        } else {
            Battle_CopyCachedUnitOrder(e->ids, data_02130510.f6c0 - 6 - i, 9);
        }
    }
    e->b2c = count;
    e->b2d = i;
    i++;
cond:
    if (i < count) goto body;
    data_02130510.f864 &= ~8;
    data_02130510.f864 &= ~4;
    MenuGraphics_ResetStatusTextCache(0);
    data_02130510.f864 &= ~2;
    return count;
}
